#!/bin/bash
# Create solution files from the template.
#   new.sh a b c        -> a.cpp b.cpp c.cpp
#   new.sh a.cpp        -> a.cpp
# Existing files are never overwritten.

TEMPLATE_FILE="$(dirname "$(readlink -f "$0")")/template.cpp"

if [ "$#" -eq 0 ]; then
  echo "Usage: $0 <name> [name...]"
  exit 1
fi

if [ ! -f "$TEMPLATE_FILE" ]; then
  echo "Error: template not found at $TEMPLATE_FILE"
  exit 1
fi

for name in "$@"; do
  target="${name%.cpp}.cpp"
  if [ -f "$target" ]; then
    echo "Skipped '$target': already exists."
  else
    cp "$TEMPLATE_FILE" "$target"
    echo "Created '$target'."
  fi
done
