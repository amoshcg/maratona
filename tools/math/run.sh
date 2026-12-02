#!/bin/bash
# Compile tools/math/<name>.cpp on first use and run it with the arguments as input.
#   run.sh gcd 12 18
DIR="$(dirname "$(readlink -f "$0")")"
NAME="$1"; shift
BIN="$DIR/.bin/$NAME"
if [ ! -f "$BIN" ] || [ "$DIR/$NAME.cpp" -nt "$BIN" ]; then
  mkdir -p "$DIR/.bin"
  g++ -O2 -std=c++23 -o "$BIN" "$DIR/$NAME.cpp" || exit 1
fi
echo "$@" | "$BIN"
