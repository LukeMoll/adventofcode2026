#!/usr/bin/env bash

MODULES="-fmodules -fsearch-include-path bits/std.cc"

mkdir -p out/
g++ $MODULES -std=c++23 -Wall -Wextra $1 -o out/$(basename "$1" .c++)