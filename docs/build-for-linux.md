# Building mkxp-oneshot for Linux

Here is instruction for building mkxp-oneshot for Linux platform. It is recommended to build everything
inside a Steam Linux Runtime container to ensure compatibility and reproducible builds.

## Building for Steam Linux Runtime

### Preparing the container

First, set up a Podman container with the Steam Linux Runtime image, which will be used for every mkxp build.

> [!TIP]
> The steps described here can be skipped if you have already created a container and performed this setup before.
> Instead, you can start the container with `podman start -ai slr3-mkxp` and do the mkxp build steps.

1. Download Steam Linux Runtime 3.0 (Sniper) image
   ```sh
   podman pull registry.gitlab.steamos.cloud/steamrt/sniper/sdk:latest
   ```
2. Create a container named `slr3-mkxp` that will be used for mkxp builds.
   Once created, the container will start, and you will enter interactive mode
   ```sh
   podman run --name slr3-mkxp --init -it \
   -h "$(hostname)" \
   -e HOME="$HOME" \
   -v /tmp:/tmp \
   -v /home:/home \
   -v /etc/passwd:/etc/passwd:ro \
   -v /etc/group:/etc/group:ro \
   registry.gitlab.steamos.cloud/steamrt/sniper/sdk:latest \
   /bin/bash -l
   ```
3. Upgrade current packages and install additional build packages
   ```sh
   apt update && apt upgrade -y
   apt install -y nasm libltdl-dev libyaml-dev
   ```
4. Install CMake 3.26
   ```sh
   curl -fsSL https://github.com/Kitware/CMake/releases/download/v3.26.6/cmake-3.26.6-linux-x86_64.sh -o /tmp/cmake-3.26.sh
   chmod +x /tmp/cmake-3.26.sh
   mkdir -p /opt/cmake
   /tmp/cmake-3.26.sh --prefix=/opt/cmake --skip-license
   ln -s /opt/cmake/bin/* /usr/local/bin/
   hash -r
   ```
5. Install Ruby 3.4 via rbenv. This will be used for build scripts and building Ruby for mkxp
   ```sh
   curl -fsSL https://github.com/rbenv/rbenv/archive/refs/tags/v1.3.2.tar.gz -o /tmp/rbenv-v1.3.2.tar.gz
   mkdir -p /opt/rbenv
   tar -xf /tmp/rbenv-v1.3.2.tar.gz -C /opt/rbenv --strip-components=1
   mkdir -p /opt/rbenv/plugins
   git clone -q https://github.com/rbenv/ruby-build.git /opt/rbenv/plugins/ruby-build

   tee /etc/profile.d/rbenv.sh >/dev/null << 'EOF'
   export RBENV_ROOT="/opt/rbenv"
   export PATH="$RBENV_ROOT/bin:$PATH"
   eval "$(rbenv init -)"
   EOF
   source /etc/profile.d/rbenv.sh

   rbenv install 3.4.13
   rbenv global 3.4.13
   ```

### Building mkxp-oneshot

Now it's time to build mkxp-oneshot. If you already have built the dependencies in `linux`, you can skip this step.

Build project dependencies:
```sh
pushd linux
make prepare
make CC=gcc-14 CXX=g++-14
popd
```

Build mkxp-oneshot:
```sh
source linux/vars.sh
CC=gcc-14 CXX=g++-14 meson setup build-linux -Dbuildtype=release
meson compile -C build-linux
```

- `linux/vars.sh` provides environment variables that are used when building mkxp. Without it, build system may try
  to use system libraries or just fail to find one when performing project generation.
- `CC=gcc-14 CXX=g++-14` is required for OpenAL >= 1.25.0 and uses C++20 standard, GCC 14 provides it.
  Not including this on dependencies build will fail to build OpenAL, and not including on project setup
  may lead to linking problems.
- To produce debug builds, omit the `-Dbuildtype` flag in the command line or use the `-Dbuildtype=debug`.
- To build with Steam support, download the [Steamworks SDK](https://partner.steamgames.com/downloads/list)
  and extract the `sdk` folder into project root directory, rename it to `steamworks_sdk`,
  and then use the `-Dsteam=true` option in Meson setup.

---

## Building natively

Install the required build packages using your package manager:

- Debian / Ubuntu:
  ```sh
  sudo apt update && sudo apt upgrade -y
  sudo apt install git ruby build-essential libtool autoconf automake pkg-config cmake meson ninja-build nasm bison libasound2-dev libpulse-dev libjack-dev libpipewire-0.3-dev libgl-dev libglvnd-dev libgles-dev libegl-dev libx11-dev libxext-dev libxrandr-dev libxcursor-dev libxfixes-dev libxi-dev libxss-dev libxkbcommon-dev libwayland-dev libdrm-dev libgbm-dev libdbus-1-dev libibus-1.0-dev libudev-dev libusb-1.0-0-dev wayland-protocols
  ```

Build project dependencies:
```sh
pushd linux
make prepare
make
popd
```

Build mkxp-oneshot:
```sh
source linux/vars.sh
meson setup build-linux -Dbuildtype=release
meson compile -C build-linux
```
