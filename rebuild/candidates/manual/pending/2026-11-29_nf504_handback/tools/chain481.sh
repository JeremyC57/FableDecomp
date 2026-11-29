#!/usr/bin/env bash
# chain481.sh <batch...>: per batch, serially (one heavy compile job at a time): runpair481 (vland HEAD / new, one path), gate438 (objgate),
# namegate438 (sandboxed name_gate HEAD v new with --test), gates481 (pk, definers from predef481, /FORCE link, xrcheck), xr2_438,
# linkv481. Each compile step carries its own timeout. Writes work/chain_<b>.done.
: ${S:?}; W=$S/w22/agentNF504; cd $W
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1
for b in "$@"; do
  bash tools/runpair481.sh $b
  python3 tools/gate438.py $b $b > work/og_$b.out 2>&1
  timeout 2400 python3 tools/namegate438.py $b > work/ng_$b.out 2>&1
  bash tools/gates481.sh $b
  python3 tools/xr2_438.py $b > work/xr2_$b.out 2>&1
  python3 tools/linkv481.py $b > work/lv_$b.out 2>&1
  echo done > work/chain_$b.done
done
