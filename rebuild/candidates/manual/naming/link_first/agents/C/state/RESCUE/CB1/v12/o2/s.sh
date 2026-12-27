#!/bin/bash
# s.sh ADDR...: HEAD text of rows, long lines cut
H=$(ls -d $L/v12/kt/head_*); for a in "$@"; do f=$(ls $H/rebuild/src/compiled/${a:0:2}/${a:2:2}/*_$a.cpp); echo "=========== $a $(basename $f)"; cut -c1-${CUT:-200} $f; echo; done
