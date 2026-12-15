#!/bin/bash
# Compile a solution with sanitizers and warnings.
#   build.sh a.cpp      -> a.out (skipped if a.out is already newer than a.cpp)

if [ -z "$1" ]; then
  echo "Usage: $0 <source_file.cpp>"
  exit 1
fi

SOURCE_FILE="$1"
OUTPUT_BINARY="${SOURCE_FILE%.*}.out"

if [ ! -f "$SOURCE_FILE" ]; then
  echo "Error: '$SOURCE_FILE' not found."
  exit 1
fi

# Skip compiling if the binary is at least as new as the source.
if [ -f "$OUTPUT_BINARY" ] && [ ! "$SOURCE_FILE" -nt "$OUTPUT_BINARY" ]; then
  echo "Already updated. Run it with: ./$OUTPUT_BINARY"
  exit 0
fi

CXX="g++"
CXXFLAGS="-g -Wall -Wshadow -std=c++23 -Wno-unused-result -Wno-sign-compare -Wno-char-subscripts"
SANITIZERS="-fsanitize=address,undefined -fno-omit-frame-pointer"

# Use the sanitizers only if their libraries are installed (libasan/libubsan).
# Checked by building an empty program, since the libraries live in different
# folders on each distro (/usr/lib64 on Fedora, /usr/lib/x86_64-linux-gnu on Ubuntu).
if echo 'int main() {}' | $CXX $SANITIZERS -x c++ - -o /dev/null 2> /dev/null; then
  CXXFLAGS="$SANITIZERS $CXXFLAGS"
else
  echo "Warning: sanitizer libraries not found, compiling without -fsanitize."
fi

echo "Compiling $SOURCE_FILE..."
if $CXX $CXXFLAGS "$SOURCE_FILE" -o "$OUTPUT_BINARY"; then
  echo "Success! Run it with: ./$OUTPUT_BINARY"
else
  echo "Compilation failed."
  exit 1
fi
