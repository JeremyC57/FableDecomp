#!/bin/bash
# c.sh ADDR...: HEAD code of rows without comment lines
H=$(ls -d $L/v12/kt/head_*); for a in "$@"; do f=$(ls $H/rebuild/src/compiled/${a:0:2}/${a:2:2}/*_$a.cpp); [ -n "$f" ] || { echo "=== $a NO SOURCE"; continue; }; echo "=== $a $(basename $f)"; grep -v "^ *//\|^$" $f | cut -c1-${CUT:-190}; echo; done
