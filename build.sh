#!/usr/bin/env bash
set -e

CXX="bear -a -- g++"
OPTS="-std=c++23 -fmodules -Wall -Wextra"

if ! [[ -d "gcm.cache" ]]; then
    # Precompile std module
    echo "gcm.cache/ not found, compiling std module..."
    $CXX $OPTS -fsearch-include-path -c bits/std.cc
fi

mkdir -p out/
$CXX $OPTS $1 -o out/$(basename "$1" .c++)
