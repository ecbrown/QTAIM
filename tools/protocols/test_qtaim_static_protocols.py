"""Focused tests for the static protocol server's path and wire handling."""

from __future__ import annotations

import os
import socket
import ssl
import tempfile
import threading
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

import qtaim_static_protocols as server


class PathSafetyTests(unittest.TestCase):
    def test_gemini_path_normalizes_inside_root_and_rejects_escape(self) -> None:
        self.assertEqual(server._decode_path("/a/../b.gmi"), "b.gmi")
        self.assertEqual(server._decode_path("/" , trailing_index="index.gmi"), "index.gmi")
        with self.assertRaises(server.RouteError):
            server._decode_path("/%2e%2e/outside")
        with self.assertRaises(server.RouteError):
            server._decode_path("/bad%5cname")
        with self.assertRaises(server.RouteError):
            server._decode_path("/bad%0dname")

    def test_gopher_root_alias_is_allowed_but_child_symlink_is_not(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            base = Path(temporary)
            generation = base / "generation"
            generation.mkdir()
            (generation / "inside.txt").write_text("inside", encoding="utf-8")
            outside = base / "outside.txt"
            outside.write_text("outside", encoding="utf-8")
            (generation / "escape.txt").symlink_to(outside)
            os.mkfifo(generation / "blocked.fifo")
            alias = base / "current"
            alias.symlink_to(generation, target_is_directory=True)

            root = server.DocumentRoot(str(alias))
            try:
                fd = root.open_regular("inside.txt")
                with os.fdopen(fd, "rb") as source:
                    self.assertEqual(source.read(), b"inside")
                with self.assertRaises(OSError):
                    root.open_regular("escape.txt")
                with self.assertRaises(OSError):
                    root.open_regular("blocked.fifo")
            finally:
                root.close()


class GeminiWireTests(unittest.TestCase):
    class FakeSocket:
        def __init__(self, request: bytes = b"", fail_send: bool = False):
            self.request_bytes = request
            self.fail_send = fail_send
            self.sent: list[bytes] = []

        def makefile(self, _mode: str):
            import io

            return io.BytesIO(self.request_bytes)

        def sendall(self, value: bytes) -> None:
            if self.fail_send:
                raise BrokenPipeError("test client closed")
            self.sent.append(value)

    def test_gemini_handler_serves_static_file_with_correct_header(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            root_path = Path(temporary)
            (root_path / "index.gmi").write_text("# capsule\n", encoding="utf-8")
            root = server.DocumentRoot(str(root_path))
            try:
                handler = server.GeminiHandler.__new__(server.GeminiHandler)
                handler.request = self.FakeSocket(
                    b"gemini://gemini.example.net/\r\n"
                )
                handler.server = type(
                    "FakeServer",
                    (),
                    {"root": root, "gemini_host": "gemini.example.net", "gemini_port": 1965},
                )()
                handler.handle()
                self.assertEqual(
                    b"".join(handler.request.sent),
                    b"20 text/gemini; charset=utf-8\r\n# capsule\n",
                )
            finally:
                root.close()

    def test_gemini_response_closes_owned_fd_when_client_disconnects(self) -> None:
        with tempfile.NamedTemporaryFile() as source:
            fd = os.open(source.name, os.O_RDONLY)
            handler = server.GeminiHandler.__new__(server.GeminiHandler)
            handler.request = self.FakeSocket(fail_send=True)
            with self.assertRaises(BrokenPipeError):
                handler._respond("20", "text/gemini", fd)
            with self.assertRaises(OSError):
                os.fstat(fd)

    def test_gemini_sni_is_checked(self) -> None:
        callback = server._sni_callback("gemini.example.net")
        callback(None, "gemini.example.net", None)
        with self.assertRaises(ssl.SSLError):
            callback(None, None, None)
        with self.assertRaises(ssl.SSLError):
            callback(None, "other.example.net", None)

    def test_gopher_listener_rejects_connection_when_worker_budget_is_full(self) -> None:
        listener = server.GopherServer("127.0.0.1", 0, server.GopherHandler)
        listener._worker_slots = threading.BoundedSemaphore(0)

        class RejectedSocket:
            closed = False

            def close(self) -> None:
                self.closed = True

        request = RejectedSocket()
        try:
            listener.process_request(request, ("127.0.0.1", 1))
            self.assertTrue(request.closed)
        finally:
            listener.server_close()

    def test_main_closes_first_listener_without_shutdown_if_second_bind_fails(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            base = Path(temporary)
            gemini_root = base / "gemini"
            gopher_root = base / "gopher"
            gemini_root.mkdir()
            gopher_root.mkdir()
            occupied = socket.socket()
            occupied.bind(("127.0.0.1", 0))
            occupied.listen()

            class FakeTLSContext:
                minimum_version = None

                def load_cert_chain(self, *_args) -> None:
                    pass

                def set_servername_callback(self, _callback) -> None:
                    pass

            args = SimpleNamespace(
                gemini_root=str(gemini_root),
                gopher_root=str(gopher_root),
                tls_cert="unused-cert.pem",
                tls_key="unused-key.pem",
                gemini_host="gemini.example.net",
                gemini_bind_address="127.0.0.1",
                gemini_port=0,
                gopher_bind_address="127.0.0.1",
                gopher_port=occupied.getsockname()[1],
                gopher_advertised_host="gopher.example.net",
                gopher_advertised_port=70,
            )
            try:
                with patch.object(server, "_arguments", return_value=args), patch.object(
                    server.ssl, "SSLContext", return_value=FakeTLSContext()
                ):
                    with self.assertRaises(OSError):
                        server.main()
            finally:
                occupied.close()


class GopherWireTests(unittest.TestCase):
    def test_exported_root_menu_info_records_use_rfc_four_field_shape(self) -> None:
        # Snapshot of the generated root gophermap in
        # ~/.local/share/qtaim-protocols/current/gopher/gophermap.
        source = "\n".join(
            [
                "iQTAIM Gopher text edition\t",
                "iStatic text copies of reviewed articles; equations use linear plain-text notation.\t",
                "iFigures and interactive scenes are described by available labels; canonical HTTPS links are in article text.\t",
                "i71 reviewed articles have text copies.\t",
                "iCanonical HTTPS visual site: https://ericcbrown.com/QTAIM/\t",
                "i\t",
                "iBrowse curated topics\t",
                "1Foundations: density, basins, and atoms\t/topics/foundations",
                "1Molecules and finite-mass examples\t/topics/molecules",
                "1Fields, motion, and time dependence\t/topics/fields-time",
                "1Relativistic and spacetime QTAIM\t/topics/relativistic",
                "1Questions and answers\t/topics/questions",
                "1Mathematics and methods\t/topics/mathematics",
                "1Essays and commentary\t/topics/essays",
                "1Worked models and controls\t/topics/models",
                "1All articles A–Z\t/topics/a-z",
            ]
        ) + "\n"
        rendered = server._format_gophermap(
            source.encode("utf-8"), "gopher.ericcbrown.com", 70
        )
        expected_rows = [
            "iQTAIM Gopher text edition\t\t\t",
            "iStatic text copies of reviewed articles; equations use linear plain-text notation.\t\t\t",
            "iFigures and interactive scenes are described by available labels; canonical HTTPS links are in article text.\t\t\t",
            "i71 reviewed articles have text copies.\t\t\t",
            "iCanonical HTTPS visual site: https://ericcbrown.com/QTAIM/\t\t\t",
            "i\t\t\t",
            "iBrowse curated topics\t\t\t",
            "1Foundations: density, basins, and atoms\t/topics/foundations\tgopher.ericcbrown.com\t70",
            "1Molecules and finite-mass examples\t/topics/molecules\tgopher.ericcbrown.com\t70",
            "1Fields, motion, and time dependence\t/topics/fields-time\tgopher.ericcbrown.com\t70",
            "1Relativistic and spacetime QTAIM\t/topics/relativistic\tgopher.ericcbrown.com\t70",
            "1Questions and answers\t/topics/questions\tgopher.ericcbrown.com\t70",
            "1Mathematics and methods\t/topics/mathematics\tgopher.ericcbrown.com\t70",
            "1Essays and commentary\t/topics/essays\tgopher.ericcbrown.com\t70",
            "1Worked models and controls\t/topics/models\tgopher.ericcbrown.com\t70",
            "1All articles A–Z\t/topics/a-z\tgopher.ericcbrown.com\t70",
        ]
        self.assertEqual(rendered, ("\r\n".join(expected_rows) + "\r\n.\r\n").encode("utf-8"))

    def test_menu_rewrites_local_rows_and_preserves_external_rows(self) -> None:
        source = (
            b"iQTAIM capsule\t\n"
            b"1Foundations\t/topics/foundations\n"
            b"0About\t/about.txt\n"
            b"1External\t/\texample.org\t70\n"
        )
        rendered = server._format_gophermap(source, "gopher.example.net", 70)
        self.assertEqual(
            rendered,
            b"iQTAIM capsule\t\t\t\r\n"
            b"1Foundations\t/topics/foundations\tgopher.example.net\t70\r\n"
            b"0About\t/about.txt\tgopher.example.net\t70\r\n"
            b"1External\t/\texample.org\t70\r\n"
            b".\r\n",
        )
        with self.assertRaises(ValueError):
            server._format_gophermap(b"0bad\rlabel\t/file.txt\n", "gopher.example.net", 70)
        with self.assertRaises(ValueError):
            server._format_gophermap(b"iMissing selector field\n", "gopher.example.net", 70)

    def test_gopher_serves_menu_nested_map_and_dot_stuffed_text(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            root_path = Path(temporary)
            (root_path / "gophermap").write_text(
                "1Topic\t/topics/foundations\n0Article\t/articles/a.txt\n",
                encoding="utf-8",
            )
            (root_path / "topics").mkdir()
            (root_path / "topics" / "foundations.gophermap").write_text(
                "iNested menu\t\n0Article\t/articles/a.txt\n", encoding="utf-8"
            )
            (root_path / "articles").mkdir()
            (root_path / "articles" / "a.txt").write_bytes(b"first\n.dot\nlast")

            root = server.DocumentRoot(str(root_path))
            listener = server.GopherServer("127.0.0.1", 0, server.GopherHandler)
            listener.root = root
            listener.advertised_host = "gopher.example.net"
            listener.advertised_port = 70
            thread = threading.Thread(target=listener.serve_forever, daemon=True)
            thread.start()
            try:
                menu = self._request(listener.server_address[1], b"\r\n")
                self.assertIn(
                    b"1Topic\t/topics/foundations\tgopher.example.net\t70\r\n",
                    menu,
                )
                nested = self._request(listener.server_address[1], b"/topics/foundations\r\n")
                self.assertIn(
                    b"0Article\t/articles/a.txt\tgopher.example.net\t70\r\n",
                    nested,
                )
                text = self._request(listener.server_address[1], b"/articles/a.txt\r\n")
                self.assertEqual(text, b"first\r\n..dot\r\nlast\r\n.\r\n")
                traversal = self._request(listener.server_address[1], b"/%2e%2e/outside\r\n")
                self.assertTrue(traversal.startswith(b"3"))
            finally:
                listener.shutdown()
                listener.server_close()
                root.close()

    @staticmethod
    def _request(port: int, data: bytes) -> bytes:
        with socket.create_connection(("127.0.0.1", port), timeout=3.0) as client:
            client.sendall(data)
            chunks = []
            while chunk := client.recv(65536):
                chunks.append(chunk)
        return b"".join(chunks)


if __name__ == "__main__":
    unittest.main()
