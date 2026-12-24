#!/usr/bin/env bash

OPTS="-std=c++23 -Wall -Wextra"

mkdir -p out/
g++ $OPTS $1 -o out/$(basename "$1" .c++)