set shell := ["bash", "-euo", "pipefail", "-c"]

default:
    @just --list

bootstrap:
    bash scripts/bootstrap.sh

configure:
    cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug

build: configure
    cmake --build build --parallel 2

run: build
    ./build/pocket_tasks

mobile: build
    ./build/pocket_tasks --mobile

test: build
    ctest --test-dir build --output-on-failure

check: test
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
