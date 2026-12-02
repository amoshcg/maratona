#!/bin/bash
# gcd.sh a b
if [ "$#" -ne 2 ]; then echo "Usage: $0 <a> <b>"; exit 1; fi
echo -n "gcd($1, $2) = "
exec "$(dirname "$(readlink -f "$0")")/run.sh" gcd "$@"
