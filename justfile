set shell := ["bash", "-euo", "pipefail", "-c"]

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
    gh workflow run ios.yml -f deploy=false

ios-deploy:
    gh workflow run ios.yml -f deploy=true

ios-status:
    gh run list --workflow ios.yml --limit 5

ios-logs run_id:
    gh run view {{quote(run_id)}} --log
