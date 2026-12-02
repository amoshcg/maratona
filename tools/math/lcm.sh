#!/bin/bash
# lcm.sh a b
if [ "$#" -ne 2 ]; then echo "Usage: $0 <a> <b>"; exit 1; fi
echo -n "lcm($1, $2) = "
exec "$(dirname "$(readlink -f "$0")")/run.sh" lcm "$@"
