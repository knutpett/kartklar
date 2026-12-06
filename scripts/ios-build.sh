#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
if [[ $(uname -s) != Darwin ]]; then
    echo 'iOS-bygg krever macOS med Xcode; kjør just ios-build fra Linux for å starte CI.' >&2
    exit 1
fi
cmake -S . -B build-ios-simulator -G Xcode \
    -DCMAKE_SYSTEM_NAME=iOS \
    -DCMAKE_OSX_SYSROOT=iphonesimulator \
    -DCMAKE_OSX_ARCHITECTURES="$(uname -m)" \
    -DCMAKE_OSX_DEPLOYMENT_TARGET=16.0 \
    -DCMAKE_XCODE_ATTRIBUTE_CODE_SIGNING_ALLOWED=NO \
    -DBUILD_TESTING=OFF
cmake --build build-ios-simulator --config Debug --target pocket_tasks --parallel 2
