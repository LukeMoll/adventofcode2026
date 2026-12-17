#!/usr/bin/env bash

OPTS="-std=c++23 -Wall -Wextra"

# .out extension makes it easier to gitignore
g++ $OPTS $1 -o $(basename "$1" .c++).out