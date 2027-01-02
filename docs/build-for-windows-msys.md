# Building mkxp-oneshot for Windows (MSYS2)

Here is instruction for building mkxp-oneshot for Windows platform.

## Preparing the environment

Download and install [MSYS2](https://www.msys2.org/#installation)
and then launch MSYS2 [UCRT64 environment](https://www.msys2.org/docs/environments/).

Install the required build packages using package manager `pacman`:
```sh
pacman -Syu
pacman -S base-devel mingw-w64-ucrt-x86_64-git mingw-w64-ucrt-x86_64-ruby mingw-w64-ucrt-x86_64-autotools mingw-w64-ucrt-x86_64-pkgconf mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-meson mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-nasm
```
(Note that the `mingw-w64-ucrt-x86_64-` prefix is the packages for UCRT64 environment)

## Building mkxp-oneshot

Now it's time to build mkxp-oneshot. If you already have built the dependencies in `windows`, you can skip this step.

Build project dependencies:
```sh
pushd windows
make prepare
make
popd
```

Build mkxp-oneshot:
```sh
source windows/vars.sh
meson setup build-ucrt64 -Dbuildtype=release
meson compile -C build-ucrt64
```

- `windows/vars.sh` provides environment variables that are used when building mkxp. Without it, build system may try
  to use system libraries or just fail to find one when performing project generation.
- To produce debug builds, omit the `-Dbuildtype` flag in the command line or use the `-Dbuildtype=debug`.
- To build with Steam support, download the [Steamworks SDK](https://partner.steamgames.com/downloads/list)
  and extract the `sdk` folder into project root directory, rename it to `steamworks_sdk`,
  and then use the `-Dsteam=true` option in Meson setup.
