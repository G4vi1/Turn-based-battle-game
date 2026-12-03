#!/usr/bin/env bash

set -euo pipefail

project_root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
build_directory="${project_root}/build-web"

emcmake cmake \
    -S "${project_root}" \
    -B "${build_directory}" \
    -G Ninja \
    -DCMAKE_BUILD_TYPE=Release

cmake --build "${build_directory}"

echo "Web build created at ${build_directory}/game.html"
