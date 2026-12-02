#!/bin/bash
# divisors.sh n
if [ "$#" -ne 1 ]; then echo "Usage: $0 <n>"; exit 1; fi
echo -n "divisors($1) = "
exec "$(dirname "$(readlink -f "$0")")/run.sh" divisors "$1"
