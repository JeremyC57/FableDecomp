#!/bin/bash
while [ -e /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/LANDING_IN_PROGRESS ]; do sleep 60; done
# mkcfg.sh <addr>... : cfg.py ROWS lines from autocfg REQ (pool class, header engine/<Class>.h)
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentDEF32
echo "ROWS=["
for a in "$@"; do c=$(awk -F'\t' -v a=$a '$1==a{print $3}' /home/user/FableDecomp/rebuild/candidates/manual/pending/2026-12-06_alloc_factories/POOL_DEF.tsv); h=$(awk -F'\t' -v a=$a '$1==a{print $12}' /home/user/FableDecomp/rebuild/candidates/manual/pending/2026-12-06_alloc_factories/POOL_DEF.tsv)
 req=$(cd $A/gen && python3 autocfg.py $c | awk '/^REQ/{for(i=2;i<=NF;i++) if($i!="FABLE_RETAIL_DEF_CLASS_BASE") printf "\x27%s\x27,",$i}')
 echo " dict(addr=\"$a\", defines=[${req%,}], includes=[\"$h\"]),  # $c"
done
echo "]"
