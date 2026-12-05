#!/usr/bin/env bash


# .out extension makes it easier to gitignore
g++ -std=c++23 $1 -o $(basename "$1" .c++).out