#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
revision=6014aa3be14ac390515e93e52698bee00a7b5bab
if [[ ! -d external/imshell/.git ]]; then
    git clone --no-checkout https://github.com/dunkbing/imshell.git external/imshell
fi
git -C external/imshell checkout --detach "$revision"
git -C external/imshell submodule update --init external/imgui
