#!/bin/bash
# Build a solution and run it on its test inputs.
#   test.sh a.cpp
# Inputs:   a*.in next to the source, plus samples/*.in in the same folder.
# Expected: the matching .ans file, if there is one (shows OK / FAIL).

if [ -z "$1" ]; then
  echo "Usage: $0 <source_file.cpp>"
  exit 1
fi

SOURCE_FILE="$1"
DIR="$(dirname "$SOURCE_FILE")"
BINARY="$DIR/$(basename "${SOURCE_FILE%.*}").out"

"$(dirname "$(readlink -f "$0")")/build.sh" "$SOURCE_FILE" > /dev/null || exit 1

shopt -s nullglob
inputs=("${SOURCE_FILE%.*}"*.in "$DIR"/samples/*.in)
if [ ${#inputs[@]} -eq 0 ]; then
  echo "No .in files found."
  exit 1
fi

status=0
for input in "${inputs[@]}"; do
  output="$("$BINARY" < "$input")"
  expected="${input%.in}.ans"
  if [ -f "$expected" ]; then
    if diff -qbB <(echo "$output") "$expected" > /dev/null; then
      echo "$input: OK"
    else
      echo "$input: FAIL"
      diff -bB <(echo "$output") "$expected" | head -20
      status=1
    fi
  else
    echo "== $input"
    echo "$output"
  fi
done
exit $status
