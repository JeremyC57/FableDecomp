#!/bin/bash
# whoinc_rows.sh LIST: rows and tests of HEAD (tree $W) that include the source or the test of a row in LIST (first step of a kit)
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; cd ${T_:-$W}; P=$(grep -oE '^[0-9a-f]{8}' $1 | sed 's/.*/_&(_test)?\\.cpp"/' | paste -sd'|')
git grep -nE "#include .*($P)" HEAD -- rebuild/src rebuild/tests | sed 's/^HEAD://'
