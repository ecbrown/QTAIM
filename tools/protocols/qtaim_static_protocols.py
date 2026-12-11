#!/usr/bin/env python3
"""Serve the QTAIM static Gemini and Gopher exports.

This is deliberately an operations tool, not part of the QTAIM library. It
serves files only: there is no CGI, search, proxying, or directory listing.
"""

from __future__ import annotations

import argparse
import errno
import mimetypes
import os
import re
import socket
import socketserver
import ssl
import stat
import sys
import threading
from pathlib import Path
from urllib.parse import unquote_to_bytes, urlsplit


MAX_GEMINI_REQUEST = 1024
MAX_GOPHER_REQUEST = 4096
MAX_GOPHERMAP = 1024 * 1024
_HOST_RE = re.compile(r"^[A-Za-z0-9.-]+$")
_PORT_RE = re.compile(r"^[0-9]{1,5}$")


class RouteError(Exception):
    def __init__(self, status: str, message: str):
        super().__init__(message)
        self.status = status
        self.message = message


class DocumentRoot:
    """A pinned directory descriptor; request paths never follow symlinks."""

    def __init__(self, configured_path: str):
        # Resolving the configured root once permits the exporter's `current`
        # generation symlink. A daemon restart pins the next generation.
        resolved = os.path.realpath(configured_path, strict=True)
        flags = os.O_RDONLY | os.O_DIRECTORY | os.O_CLOEXEC
        self.fd = os.open(resolved, flags)
        if not stat.S_ISDIR(os.fstat(self.fd).st_mode):
            os.close(self.fd)
            raise ValueError(f"document root is not a directory: {configured_path}")
        self.configured_path = configured_path
        self.resolved_path = resolved

    def close(self) -> None:
        if self.fd >= 0:
            os.close(self.fd)
            self.fd = -1

    def open_regular(self, relative_path: str) -> int:
        parts = relative_path.split("/")
        if not parts or any(part in ("", ".", "..") for part in parts):
            raise FileNotFoundError(errno.ENOENT, "invalid relative path")

        directory_fd = os.dup(self.fd)
        try:
            for part in parts[:-1]:
                child_fd = os.open(
                    part,
                    os.O_RDONLY | os.O_DIRECTORY | os.O_NOFOLLOW | os.O_CLOEXEC | os.O_NONBLOCK,
                    dir_fd=directory_fd,
                )
                os.close(directory_fd)
                directory_fd = child_fd
            file_fd = os.open(
                parts[-1],
                os.O_RDONLY | os.O_NOFOLLOW | os.O_CLOEXEC | os.O_NONBLOCK,
                dir_fd=directory_fd,
            )
            if not stat.S_ISREG(os.fstat(file_fd).st_mode):
                os.close(file_fd)
                raise FileNotFoundError(errno.ENOENT, "not a regular file")
            return file_fd
        finally:
            os.close(directory_fd)


def _host_name(value: str, option: str) -> str:
    value = value.rstrip(".")
    if not value or not _HOST_RE.fullmatch(value):
        raise argparse.ArgumentTypeError(f"{option} must be a DNS hostname")
    return value.lower()


def _port(value: str) -> int:
    if not _PORT_RE.fullmatch(value):
        raise argparse.ArgumentTypeError("port must be an integer from 1 to 65535")
    port = int(value)
    if not 1 <= port <= 65535:
        raise argparse.ArgumentTypeError("port must be an integer from 1 to 65535")
    return port


def _decode_path(path: str, *, trailing_index: str | None = None) -> str:
    """Percent-decode and normalize a URL path without permitting root escape."""
    try:
        decoded = unquote_to_bytes(path).decode("utf-8", errors="strict")
    except UnicodeDecodeError as exc:
        raise RouteError("59", "Path is not valid UTF-8") from exc
    if "\x00" in decoded or "\r" in decoded or "\n" in decoded or "\\" in decoded:
        raise RouteError("59", "Invalid path")

    stack: list[str] = []
    for component in decoded.split("/"):
        if component in ("", "."):
            continue
        if component == "..":
            if not stack:
                raise RouteError("59", "Path leaves the document root")
            stack.pop()
        else:
            stack.append(component)

    if trailing_index and (not decoded or decoded.endswith("/")):
        stack.append(trailing_index)
    if not stack:
        raise RouteError("51", "Not found")
    return "/".join(stack)


def _mime_type(path: str) -> str:
    suffix = Path(path).suffix.lower()
    if suffix == ".gmi":
        return "text/gemini; charset=utf-8"
    if suffix in (".txt", ".gophermap"):
        return "text/plain; charset=utf-8"
    mime, _encoding = mimetypes.guess_type(path)
    if mime is None:
        return "application/octet-stream"
    if mime.startswith("text/") or mime in ("application/json", "application/xml"):
        return f"{mime}; charset=utf-8"
    return mime


class ThreadedTCPServer(socketserver.ThreadingMixIn, socketserver.TCPServer):
    allow_reuse_address = True
    daemon_threads = True
    block_on_close = False
    max_workers = 32

    def __init__(self, address: str, port: int, handler: type[socketserver.BaseRequestHandler]):
        self._worker_slots = threading.BoundedSemaphore(self.max_workers)
        self.address_family = socket.AF_INET6 if ":" in address else socket.AF_INET
        self._address = address
        super().__init__((address, port), handler, bind_and_activate=False)
        try:
            if self.address_family == socket.AF_INET6:
                # `::` may serve IPv4 too where the host kernel permits dual-stack.
                self.socket.setsockopt(socket.IPPROTO_IPV6, socket.IPV6_V6ONLY, 0)
            self.server_bind()
            self.server_activate()
        except Exception:
            self.server_close()
            raise

    def server_bind(self) -> None:
        super().server_bind()

    def process_request(self, request: socket.socket, client_address: tuple) -> None:
        # Refuse excess connections instead of allowing unbounded thread growth.
        if not self._worker_slots.acquire(blocking=False):
            request.close()
            return
        try:
            super().process_request(request, client_address)
        except Exception:
            self._worker_slots.release()
            raise

    def process_request_thread(self, request: socket.socket, client_address: tuple) -> None:
        try:
            super().process_request_thread(request, client_address)
        finally:
            self._worker_slots.release()


class GeminiHandler(socketserver.BaseRequestHandler):
    server: "GeminiServer"

    def setup(self) -> None:
        # Bound the TLS handshake itself, not only post-handshake request reads.
        self.request.settimeout(20.0)
        self.request = self.server.ssl_context.wrap_socket(self.request, server_side=True)
        self.request.settimeout(20.0)

    def _respond(self, status: str, meta: str, body_fd: int | None = None) -> None:
        meta_bytes = meta.encode("utf-8")
        if (
            len(status) != 2
            or not status.isdigit()
            or len(meta_bytes) > 1024
            or b"\r" in meta_bytes
            or b"\n" in meta_bytes
        ):
            if body_fd is not None:
                os.close(body_fd)
                body_fd = None
            header = b"50 Temporary failure\r\n"
            body = None
        else:
            header = status.encode("ascii") + b" " + meta_bytes + b"\r\n"
            body = os.fdopen(body_fd, "rb") if body_fd is not None else None
            body_fd = None  # ownership transferred to `body` before any socket write
        try:
            self.request.sendall(header)
            if body is not None:
                with body:
                    while chunk := body.read(65536):
                        self.request.sendall(chunk)
        finally:
            if body is not None:
                body.close()

    def handle(self) -> None:
        body_fd: int | None = None
        try:
            source = self.request.makefile("rb")
            try:
                line = source.readline(MAX_GEMINI_REQUEST + 3)
            finally:
                source.close()
            if not line.endswith(b"\r\n") or len(line) > MAX_GEMINI_REQUEST + 2:
                raise RouteError("59", "Malformed or overlong request")
            try:
                request_url = line[:-2].decode("utf-8", errors="strict")
                parsed = urlsplit(request_url)
                host = parsed.hostname
                port = parsed.port
            except (UnicodeDecodeError, ValueError) as exc:
                raise RouteError("59", "Malformed URL") from exc
            if (
                parsed.scheme.lower() != "gemini"
                or host is None
                or parsed.username is not None
                or parsed.password is not None
                or parsed.fragment
            ):
                raise RouteError("59", "Expected an absolute Gemini URL")
            if host.lower().rstrip(".") != self.server.gemini_host:
                raise RouteError("53", "Proxy requests are not supported")
            if port not in (None, self.server.gemini_port):
                raise RouteError("53", "Proxy requests are not supported")
            if parsed.query:
                raise RouteError("59", "Queries are not supported")

            relative = _decode_path(parsed.path, trailing_index="index.gmi")
            try:
                body_fd = self.server.root.open_regular(relative)
            except (FileNotFoundError, NotADirectoryError, PermissionError, OSError) as exc:
                if isinstance(exc, OSError) and exc.errno not in (
                    None,
                    errno.ENOENT,
                    errno.ENOTDIR,
                    errno.ELOOP,
                    errno.EACCES,
                    errno.EPERM,
                ):
                    raise
                raise RouteError("51", "Not found") from exc
            body_to_send = body_fd
            body_fd = None
            self._respond("20", _mime_type(relative), body_to_send)
        except RouteError as exc:
            self._respond(exc.status, exc.message)
        except (BrokenPipeError, ConnectionResetError, TimeoutError, ssl.SSLError):
            pass
        except Exception as exc:  # keep one malformed request from stopping the service
            print(f"Gemini request failed: {exc}", file=sys.stderr)
            try:
                self._respond("50", "Temporary failure")
            except OSError:
                pass
        finally:
            if body_fd is not None:
                os.close(body_fd)


class GeminiServer(ThreadedTCPServer):
    def __init__(self, address: str, port: int, handler: type[socketserver.BaseRequestHandler]):
        super().__init__(address, port, handler)
        self.gemini_host = ""
        self.gemini_port = port
        self.root: DocumentRoot
        self.ssl_context: ssl.SSLContext


def _validate_selector(selector: str) -> str:
    try:
        decoded = unquote_to_bytes(selector).decode("utf-8", errors="strict")
    except UnicodeDecodeError as exc:
        raise ValueError("selector must be UTF-8") from exc
    if "\x00" in decoded or "\r" in decoded or "\n" in decoded or "\\" in decoded:
        raise ValueError("selector contains an invalid character")
    stack: list[str] = []
    for component in decoded.lstrip("/").split("/"):
        if component in ("", "."):
            continue
        if component == "..":
            if not stack:
                raise ValueError("selector leaves the document root")
            stack.pop()
        else:
            stack.append(component)
    return "/".join(stack)


def _format_gophermap(data: bytes, advertised_host: str, advertised_port: int) -> bytes:
    try:
        text = data.decode("utf-8", errors="strict")
    except UnicodeDecodeError as exc:
        raise ValueError("gophermap is not UTF-8") from exc
    if text.startswith("\ufeff"):
        raise ValueError("gophermap must not have a UTF-8 BOM")
    output: list[str] = []
    for raw in text.split("\n"):
        if raw.endswith("\r"):
            raw = raw[:-1]
        if not raw:
            continue
        if "\r" in raw or "\x00" in raw:
            raise ValueError("gophermap contains an invalid control character")
        fields = raw.split("\t")
        if len(fields) == 2 and fields[0].startswith("i") and fields[1] == "":
            # Exporter info records use `iText<TAB>`; RFC 1436 menus have
            # selector, host, and port fields even for information items.
            output.append(f"{fields[0]}\t\t\t")
        elif len(fields) == 2:
            item, selector = fields
            if not item or item[0] not in "01" or "\r" in item:
                raise ValueError("local gophermap rows must be type 0 or 1")
            _validate_selector(selector)
            output.append(f"{item}\t{selector}\t{advertised_host}\t{advertised_port}")
        elif len(fields) == 4:
            if any("\r" in field for field in fields):
                raise ValueError("gophermap row contains a carriage return")
            if not fields[0] or fields[0][0] not in "0123456789+ghisIT":
                raise ValueError("external gophermap row has an invalid item type")
            output.append(raw)
        else:
            raise ValueError("gophermap row must be an info row or have 2/4 tab fields")
    return ("\r\n".join(output) + "\r\n.\r\n").encode("utf-8")


def _gopher_selector(selector: str) -> tuple[str, bool]:
    if selector in ("", "/"):
        return "gophermap", True
    relative = _validate_selector(selector)
    if not relative:
        return "gophermap", True
    if relative.endswith("/"):
        relative = relative.rstrip("/")
    return relative, False


class GopherHandler(socketserver.BaseRequestHandler):
    server: "GopherServer"

    def setup(self) -> None:
        self.request.settimeout(20.0)

    def _error(self, message: str) -> None:
        safe = message.replace("\r", " ").replace("\n", " ").replace("\t", " ")
        self.request.sendall(f"3{safe}\t\t\t\r\n.\r\n".encode("utf-8"))

    def _send_text_file(self, fd: int) -> None:
        with os.fdopen(fd, "rb") as source:
            # Validate fully before writing, so a malformed source cannot
            # splice a forged protocol line into the response.
            for line in source:
                if line.endswith(b"\n"):
                    line = line[:-1]
                if line.endswith(b"\r"):
                    line = line[:-1]
                if b"\r" in line:
                    raise ValueError("text file contains an embedded carriage return")
            source.seek(0)
            while line := source.readline():
                if line.endswith(b"\n"):
                    line = line[:-1]
                if line.endswith(b"\r"):
                    line = line[:-1]
                if line.startswith(b"."):
                    line = b"." + line
                self.request.sendall(line + b"\r\n")
        self.request.sendall(b".\r\n")

    def handle(self) -> None:
        try:
            source = self.request.makefile("rb")
            try:
                line = source.readline(MAX_GOPHER_REQUEST + 3)
            finally:
                source.close()
            if not line.endswith(b"\r\n") or len(line) > MAX_GOPHER_REQUEST + 2:
                self._error("Malformed or overlong selector")
                return
            request = line[:-2]
            if b"\t" in request:
                self._error("Search and Gopher+ requests are not supported")
                return
            try:
                selector = request.decode("utf-8", errors="strict")
                relative, root_menu = _gopher_selector(selector)
            except (UnicodeDecodeError, ValueError) as exc:
                self._error(str(exc))
                return

            fd: int | None = None
            is_menu = root_menu or relative.endswith(".gophermap")
            if not root_menu and not is_menu:
                try:
                    fd = self.server.root.open_regular(relative + ".gophermap")
                    is_menu = True
                    relative += ".gophermap"
                except OSError:
                    pass
            if is_menu:
                if fd is None:
                    try:
                        fd = self.server.root.open_regular(relative)
                    except OSError as exc:
                        if root_menu:
                            self._error("Gopher menu not found")
                            return
                        self._error("Gopher menu not found")
                        return
                with os.fdopen(fd, "rb") as menu:
                    data = menu.read(MAX_GOPHERMAP + 1)
                if len(data) > MAX_GOPHERMAP:
                    self._error("Gopher menu is too large")
                    return
                try:
                    rendered = _format_gophermap(
                        data,
                        self.server.advertised_host,
                        self.server.advertised_port,
                    )
                    self.request.sendall(rendered)
                except ValueError as exc:
                    self._error(f"Invalid Gopher menu: {exc}")
                return

            if fd is None:
                try:
                    fd = self.server.root.open_regular(relative)
                except OSError:
                    self._error("File not found")
                    return
            mime = _mime_type(relative)
            if mime.startswith("text/") or mime in ("application/json", "application/xml"):
                text_fd = fd
                fd = None  # `_send_text_file` owns and closes the descriptor
                try:
                    self._send_text_file(text_fd)
                except ValueError as exc:
                    self._error(str(exc))
            else:
                binary_fd = fd
                fd = None
                with os.fdopen(binary_fd, "rb") as binary:
                    while chunk := binary.read(65536):
                        self.request.sendall(chunk)
        except (BrokenPipeError, ConnectionResetError, TimeoutError):
            pass
        except Exception as exc:
            print(f"Gopher request failed: {exc}", file=sys.stderr)
            try:
                self._error("Temporary failure")
            except OSError:
                pass


class GopherServer(ThreadedTCPServer):
    def __init__(self, address: str, port: int, handler: type[socketserver.BaseRequestHandler]):
        super().__init__(address, port, handler)
        self.root: DocumentRoot
        self.advertised_host = ""
        self.advertised_port = 70


def _sni_callback(expected_host: str):
    def validate_sni(sock: ssl.SSLSocket, server_name: str | None, _context: ssl.SSLContext) -> None:
        if server_name is None or server_name.lower().rstrip(".") != expected_host:
            raise ssl.SSLError("Gemini requires the configured hostname in TLS SNI")

    return validate_sni


def _arguments() -> argparse.Namespace:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--gemini-root", required=True, help="Gemini document root (resolved once at startup)")
    parser.add_argument("--gopher-root", required=True, help="Gopher document root (resolved once at startup)")
    parser.add_argument("--tls-cert", required=True, help="PEM certificate for the Gemini hostname")
    parser.add_argument("--tls-key", required=True, help="PEM private key for the Gemini certificate")
    parser.add_argument("--gemini-host", type=lambda v: _host_name(v, "--gemini-host"),
                        default="gemini.ericcbrown.com")
    parser.add_argument("--gemini-bind-address", default="127.0.0.1")
    parser.add_argument("--gemini-port", type=_port, default=1965)
    parser.add_argument("--gopher-bind-address", default="127.0.0.1")
    parser.add_argument("--gopher-port", type=_port, default=7070)
    parser.add_argument("--gopher-advertised-host",
                        type=lambda v: _host_name(v, "--gopher-advertised-host"),
                        default="gopher.ericcbrown.com")
    parser.add_argument("--gopher-advertised-port", type=_port, default=70)
    return parser.parse_args()


def main() -> int:
    args = _arguments()
    gemini_root: DocumentRoot | None = None
    gopher_root: DocumentRoot | None = None
    servers: list[ThreadedTCPServer] = []
    serving: list[ThreadedTCPServer] = []
    try:
        gemini_root = DocumentRoot(args.gemini_root)
        gopher_root = DocumentRoot(args.gopher_root)
        context = ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER)
        context.minimum_version = ssl.TLSVersion.TLSv1_2
        context.load_cert_chain(args.tls_cert, args.tls_key)
        context.set_servername_callback(_sni_callback(args.gemini_host))

        gemini = GeminiServer(args.gemini_bind_address, args.gemini_port, GeminiHandler)
        servers.append(gemini)
        gopher = GopherServer(args.gopher_bind_address, args.gopher_port, GopherHandler)
        servers.append(gopher)
        gemini.root = gemini_root
        gemini.gemini_host = args.gemini_host
        gemini.ssl_context = context
        gopher.root = gopher_root
        gopher.advertised_host = args.gopher_advertised_host
        gopher.advertised_port = args.gopher_advertised_port
        print(
            f"Gemini {args.gemini_bind_address}:{args.gemini_port} ({args.gemini_host}) "
            f"from {gemini_root.resolved_path}",
            file=sys.stderr,
        )
        print(
            f"Gopher {args.gopher_bind_address}:{args.gopher_port} "
            f"(advertises {args.gopher_advertised_host}:{args.gopher_advertised_port}) "
            f"from {gopher_root.resolved_path}",
            file=sys.stderr,
        )
        threads = [
            (gemini, threading.Thread(target=gemini.serve_forever, name="qtaim-gemini", daemon=True)),
            (gopher, threading.Thread(target=gopher.serve_forever, name="qtaim-gopher", daemon=True)),
        ]
        for active_server, thread in threads:
            thread.start()
            serving.append(active_server)
        for _active_server, thread in threads:
            thread.join()
    except KeyboardInterrupt:
        pass
    finally:
        # shutdown() waits for serve_forever() and must not be called for a
        # listener whose peer bind failed before any serving thread started.
        for active_server in serving:
            active_server.shutdown()
        for listener in servers:
            listener.server_close()
        if gemini_root is not None:
            gemini_root.close()
        if gopher_root is not None:
            gopher_root.close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
