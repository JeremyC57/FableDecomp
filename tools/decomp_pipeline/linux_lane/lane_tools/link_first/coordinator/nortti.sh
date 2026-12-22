#!/bin/bash
# nortti.sh KIT [write]: vftables of classes without RTTI: vtgate2 cannot find them, so session_kit/vtnortti.py reads every slot against the retail table the kit's tables bind to the ??_7 symbol.
# The kit's TABLE_CHANGES and SELF_SYMBOLS are applied in $W for the run and reset. Logs: kit/logs/vtnortti_<a>.txt, vt_<a>.expected; `write` also writes VT_ACCEPT.tsv.
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/ne/NE2.env; D=$S/ne/ne2; cd $W; K=$1; N=$S/codex_review/kits/$K; O=$S/gen4/kitwork/$K/_work/obj; C=tools/decomp_pipeline/linux_lane/lane_tools/coordinator; T=$D/t/nr_$K; rm -rf $T; mkdir -p $T
[ -z "$(git status --porcelain | head -1)" ] || { echo "NORTTI_STOP tree not clean"; exit 1; }
source $S/wine/env.sh > /dev/null 2>&1; export FABLE_ROOT=$W FABLE_REPO=$W W PYTHONDONTWRITEBYTECODE=1; echo "$K at $(git rev-parse --short=10 HEAD)"
python3 - $N/SELF_SYMBOLS.tsv <<'P'
import sys
new={l.split('\t')[0]:l for l in open(sys.argv[1]).read().splitlines()[1:] if l.strip()}; p='rebuild/oracles/self_symbols.tsv'
s=open(p).read().rstrip('\n').split('\n'); have=set(); o=[]
for l in s:
    a=l.split('\t')[0]
    if a in new:
        if a not in have: o.append(new[a]); have.add(a)
    else: o.append(l)
open(p,'w').write('\n'.join(o+[new[a] for a in new if a not in have])+'\n')
P
python3 tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/apply_table.py $S/gen4/kitwork/$K/tc.tsv | tail -1 | cut -c1-200
for a in $(grep -E " (DIFFERS|SAME_AS_HEAD) " $D/rg/$K/vt.log | cut -d' ' -f1); do
  timeout 600 python3 -B $C/vtgate2.py $O/$a.new.obj 2>&1 | sed "s/^$a\.new\.obj/$a.obj/" > $T/vt_$a.expected; timeout 600 python3 -B $C/session_kit/vtnortti.py $O/$a.new.obj 2>&1 | sed "s/^$a\.new\.obj/$a.obj/" > $T/vtnortti_$a.txt
  echo "$a $(tail -1 $T/vtnortti_$a.txt)"; grep -E "BAD|LONGER|not found|SHORT" $T/vtnortti_$a.txt | grep -v "^GATE2" | cut -c1-230 | sed 's/^/    /'; done
git checkout -q -- .; git status --porcelain | head -2; echo NORTTI_END
