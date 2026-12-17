#!/bin/bash
# selfchk.sh OLD.obj NEW.obj : for every NEW COMDAT, list landed rows whose Leaf is that symbol
cd /tmp/claude-0/s/998039617953/scratchpad/p4c/ncm
python3 chg.py $1 $2 | awk '$1=="NEW"{print $2}' | while read s; do r=$(grep -rlF -- "// Leaf: $s" ../../wt_p4c10/rebuild/src/compiled | head -3 | xargs -r -n1 basename | tr '\n' ' '); [ -n "$r" ] && echo "SELF $s -> $r"; done; echo selfchk_done
