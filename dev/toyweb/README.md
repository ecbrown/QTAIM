# dev/toyweb: the interface of the toy page, and its checks

`build.sh` builds the page's WebAssembly module and the native values of its agreement check from `dev/toylc` and the
sources here, into `site/assets/research-toy-lchem/`. `check.sh` builds again and compares with those assets, checks the
article, and runs the page in headless Chrome. `test_check_tools.sh` tests the programs that `check.sh` runs
(`check_article.c`, `check_report.c`, `last_cpus.sh`) and needs neither a browser nor a build of the page.

## libexpat, for `check_article.c` only

`check_article.c` reads the article with libexpat, the XML library that Python's ElementTree is built on, so that the two
give the same verdict. It is a development tool. Nothing in the library build or in the toy's own CMake file uses libexpat,
and no CMake file refers to this folder; the site build reaches libexpat only through Python's `xml.etree`, which needs no
header.

How the program finds libexpat:

- `check.sh` and `test_check_tools.sh` compile it with `${EXPAT_CFLAGS}` before the source file and `${EXPAT_LIBS}` after
  it; the second defaults to `-lexpat`, the first to nothing. The compiler therefore finds `expat.h` and the library on
  its own paths. The packages are `libexpat1-dev` (Debian, Ubuntu), `expat-devel` (Fedora) and `expat` (Arch).
- Where they are elsewhere (a Homebrew or vcpkg prefix, a build in the home folder), name them in the two variables:

      EXPAT_CFLAGS="$(pkg-config --cflags expat)" EXPAT_LIBS="$(pkg-config --libs expat)" dev/toyweb/check.sh
      EXPAT_CFLAGS="-I$PREFIX/include" EXPAT_LIBS="-L$PREFIX/lib -lexpat" dev/toyweb/test_check_tools.sh

- By hand: `cc -std=c17 -O2 dev/toyweb/check_article.c -lexpat -o check_article`.

A compiler error that `expat.h` is missing means the header package is not installed. Expat 2.9 and later are handled: the
program calls the 64-bit position functions when the header says that they exist.
