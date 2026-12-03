#!/usr/bin/env bash

set -euo pipefail

project_root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
build_directory="${project_root}/build-web"

if [[ ! -f "${build_directory}/game.html" ]]; then
    echo "game.html was not found. Run scripts/build-web.sh first."
    exit 1
fi

echo "Open http://localhost:8000/game.html"
python3 -m http.server 8000 --directory "${build_directory}"
