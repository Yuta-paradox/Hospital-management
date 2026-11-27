#!/bin/sh
set -eu
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src/*.cpp -o hospital
echo "Build successful. Run with: ./hospital"
