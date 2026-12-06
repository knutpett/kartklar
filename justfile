set shell := ["bash", "-euo", "pipefail", "-c"]

default:
    @just --list

bootstrap:
    bash scripts/bootstrap.sh

configure:
    cmake --preset linux-debug

build: configure
    cmake --build --preset linux-debug

ide: configure
    /home/knutpett/src/qtcreator/build/qtc21/qtcreator/bin/qtcreator -client "{{justfile_directory()}}/CMakeLists.txt"

run: build
    ./build/pocket_tasks

mobile: build
    ./build/pocket_tasks --mobile

test: build
    ctest --preset linux-debug

selection-check: configure
    cmake --build --preset linux-debug --target text_selection_check
    ./build/text_selection_check

check: test selection-check
    ./build/pocket_tasks --mobile --smoke

ios-build:
    gh workflow run ios.yml

ios-deploy:
    @echo "TestFlight er ikke satt opp. Krever Apple Developer-medlemskap og signering." >&2
    @exit 1

ios-status:
    gh run list --workflow ios.yml --limit 5

ios-logs run_id:
    gh run view {{quote(run_id)}} --log

# Kjøres på macOS-runner; ingen Apple-konto eller signering.
ios-build-local:
    bash scripts/ios-build.sh

ios-simulator: ios-build-local
    python3 scripts/ios-simulator.py

ios-artifacts run_id:
    gh run download {{quote(run_id)}} --dir build-ios-artifacts/{{quote(run_id)}}
