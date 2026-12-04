# Initial cache for the C-only build: every optional part off, so only a C17 compiler, threads and CMake are used.
#   cmake -C cmake/qtaim_c_only.cmake -S . -B build-c
set(QTAIM_ENABLE_WOLFRAM          OFF CACHE BOOL "")
set(QTAIM_ENABLE_OPENMP           OFF CACHE BOOL "")
set(QTAIM_USE_SYSTEM_BLAS         OFF CACHE BOOL "")
set(QTAIM_FETCH_LAPACK            OFF CACHE BOOL "")
set(QTAIM_ENABLE_LIBCINT_PROVIDER OFF CACHE BOOL "")
