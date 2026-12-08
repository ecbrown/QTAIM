# QTAIM site editions

Build the website and text edition with Python 3.10 or later from the QTAIM checkout.

```sh
python -m pip install -r requirements.txt
python tools/build_site.py
python tools/build_site.py --preview
```

The public build writes `docs/`; the text edition starts at `docs/text/index.html`.
The preview writes `preview/` and includes available articles still under review.
The local reviewed study bundle contains the public snapshots and scene files.
Building these editions reproduces the published data from that bundle. Computing
new electronic-structure results is a separate workflow.

## The public sites on this machine

- Gemini personal home: `gemini://gemini.ericcbrown.com/`
- Gemini QTAIM project: `gemini://gemini.ericcbrown.com/qtaim/`
- Gopher personal home: `gopher://gopher.ericcbrown.com/1`
- Gopher QTAIM project: `gopher://gopher.ericcbrown.com/1/qtaim/`

The Gemini certificate is pinned by clients that use trust on first use. Its
key and certificate stay in `~/.local/share/qtaim-protocols/tls/`. The
`qtaim-protocols.service` user unit listens on TCP 1965 and on loopback TCP
7070. The system `qtaim-gopher-proxy.socket` exposes Gopher on TCP 70 and
forwards it to the user service.

## Adding a project or publishing an update

Personal source pages live here.

- Gemini: `~/.local/share/qtaim-protocols/personal/gemini/index.gmi`
- Gopher: `~/.local/share/qtaim-protocols/personal/gopher/gophermap`

Put a new project's static files beside the corresponding landing page and add
a link there. Gemtext uses one link per line. A local Gopher menu uses two fields
separated by a tab. Start the first field with item type 1 for a menu and 0 for
a plain text document. Use `i` with an empty second field for informational
lines. A selector such as `/project/` opens `project.gophermap`. The publisher
fills the `/qtaim/` project from the reviewed site build.

After editing the personal pages or rebuilding the reviewed site, run:

```sh
python tools/protocols/publish.py
```

The publisher stages a new generation, checks that every article in the
reviewed HTML build has both protocol copies, then switches the `current`
link and restarts the user service. Older generations remain under
`~/.local/share/qtaim-protocols/releases/`.

View runtime status with `systemctl --user status qtaim-protocols.service`
and `systemctl status qtaim-gopher-proxy.socket`. Test the protocol server with
`python -m unittest discover -s tools/protocols`.
