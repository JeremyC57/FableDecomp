#!/bin/bash
# wf.sh SECONDS FILE PATTERN: wait at most SECONDS until PATTERN stands in FILE
for i in $(seq 1 $(($1/5))); do grep -qE "$3" $2 2>/dev/null && { echo found; exit 0; }; sleep 5; done; echo "not yet"
