#!/usr/bin/env bash

# Configures, builds, and runs the native desktop game in the project Nix shell.
set -euo pipefail

project_root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
build_directory="${project_root}/build-desktop-nix"
build_only=false

if [[ "${1:-}" == "--build-only" ]]; then
    build_only=true
fi

# Re-enter this script with every compiler and native Raylib dependency loaded.
if [[ -z "${IN_NIX_SHELL:-}" ]]; then
    exec nix develop "${project_root}" --command "${BASH_SOURCE[0]}" "$@"
fi

cmake_arguments=(
    -S "${project_root}"
    -B "${build_directory}"
    -G Ninja
    -DCMAKE_BUILD_TYPE=Release
)

# Reuse the Raylib source already downloaded by the web build when available.
raylib_source="${project_root}/build-web/_deps/raylib-src"
if [[ -d "${raylib_source}" ]]; then
    cmake_arguments+=("-DFETCHCONTENT_SOURCE_DIR_RAYLIB=${raylib_source}")
fi

cmake "${cmake_arguments[@]}"
cmake --build "${build_directory}" -j2

if [[ "${build_only}" == true ]]; then
    echo "Desktop build created at ${build_directory}/game"
    exit 0
fi

# Nix supplies the OpenGL headers and linker libraries used at build time, but
# on non-NixOS systems the actual Mesa/NVIDIA driver belongs to the host. Put
# that driver directory first so GLX does not mix Nix's loader with Ubuntu's
# vendor driver (which otherwise causes "No GLXFBConfigs returned").
host_graphics_library_directory=""
for candidate in /usr/lib/x86_64-linux-gnu /usr/lib64; do
    if [[ -e "${candidate}/libGLX_mesa.so.0" || -e "${candidate}/libGLX_nvidia.so.0" ]]; then
        host_graphics_library_directory="${candidate}"
        break
    fi
done

if [[ -n "${host_graphics_library_directory}" ]]; then
    export LD_LIBRARY_PATH="${host_graphics_library_directory}${LD_LIBRARY_PATH:+:${LD_LIBRARY_PATH}}"
fi

exec "${build_directory}/game"
