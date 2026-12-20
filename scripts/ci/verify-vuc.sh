#!/bin/sh
set -eu
cd "$(dirname "$0")/../.."
docker build --platform linux/amd64 -t revcl-vuc-period tools/vuc
docker run --rm --platform linux/amd64 -v "$PWD:/work" -w /work \
    --user "$(id -u):$(id -g)" -e HOME=/tmp revcl-vuc-period sh -ec '
    sh scripts/ci/bootstrap_vuc.sh
    cmake --preset historical-vuc
    cmake --build --preset historical-vuc
    ctest --preset historical-vuc --output-on-failure
'
