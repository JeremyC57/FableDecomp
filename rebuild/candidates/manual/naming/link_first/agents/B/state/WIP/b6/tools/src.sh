#!/bin/bash
# src.sh ADDR.. : print row sources (long lines cut)
source /opt/fable_lane/p9_b6.env
for a in "$@"; do f=$(ls $W/rebuild/src/compiled/00/${a:2:2}/*_$a.cpp); echo "=== ${f#$W/}"; cut -c1-${CUT:-190} $f; done
