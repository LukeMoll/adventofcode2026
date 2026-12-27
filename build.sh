#!/usr/bin/env bash

CXX="bear -a -- g++"

MODULES="-fmodules -fsearch-include-path bits/std.cc"

mkdir -p out/
$CXX $MODULES -std=c++23 -Wall -Wextra $1 -o out/$(basename "$1" .c++)