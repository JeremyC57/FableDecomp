#!/bin/bash
# vtk.sh KIT OBJDIR [write] : vtgate2 on every new object with a class table, against the name tables as the KIT leaves them (gate step 6, which the pre-check skips).
# A row with a VT_ACCEPT line must give its recorded verdict; `write` makes the records (logs/vt_<a>.expected, logs/vtnortti_<a>.txt). Works on links in $L/vtk only.
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; W=${TREE:-$W}; export W FABLE_ROOT=$W FABLE_REPO=$W; cd $W; K=$KITS/$1; O=$2; X=$L/vtk; R=$W; C=$R/tools/decomp_pipeline/linux_lane/lane_tools/coordinator
rm -rf "${X:?}"; mkdir -p $X/w/rebuild/oracles
for p in $(ls -A | grep -vxE 'rebuild|\.git'); do ln -s "$R/$p" "$X/w/$p"; done; for p in $(ls rebuild | grep -vx oracles); do ln -s "$R/rebuild/$p" "$X/w/rebuild/$p"; done; for p in $(ls rebuild/oracles | grep -vx reloc_bindings.tsv); do ln -s "$R/rebuild/oracles/$p" "$X/w/rebuild/oracles/$p"; done
python3 - $K $X <<'P'
import sys,os
K,X=sys.argv[1:]; g=lambda p:[l.split('\t') for l in open(p,encoding='utf-8',errors='surrogateescape').read().splitlines()]
t=g('rebuild/oracles/reloc_bindings.tsv'); c=g(K+'/TABLE_CHANGES.tsv')[1:]; d={(q[1].split(' -> ')[0],q[2]) for q in c if q[0] in('delete','replace')}; n=[q for q in t if tuple(q[:2]) not in d]; h={tuple(q[:2]) for q in n}
for q in c:
    if q[0] in('add','replace') and (q[1].split(' -> ')[-1],q[2]) not in h: n.append([q[1].split(' -> ')[-1]]+q[2:5]); h.add((n[-1][0],n[-1][1]))
open(X+'/w/rebuild/oracles/reloc_bindings.tsv','w',encoding='utf-8',errors='surrogateescape').write('\n'.join('\t'.join(q) for q in n)+'\n')
open(X+'/selfs.tsv','w').write(''.join('\t'.join(q[:2])+'\n' for q in g(K+'/SELF_SYMBOLS.tsv')))
P
t=0; bad=0; for f in $O/*.new.obj; do a=$(basename $f .new.obj); [ "$(llvm-objdump -t $f | grep -cF '??_7')" -gt 0 ] || continue; t=$((t+1)); export VTG_EXTRA=$X/selfs.tsv VTG_HEAD_BINDINGS=$R/rebuild/oracles/reloc_bindings.tsv
  W=$X/w timeout 300 python3 -B $C/vtgate2.py $f 2>&1 | grep -v '^VTG_EXTRA' | sed "s/^$a\.new\.obj/$a.obj/" > $X/vt_$a.expected; v=$(tail -1 $X/vt_$a.expected); [ "$v" = "GATE2 OK" ] && continue
  if grep -qP "^$a\t" $K/VT_ACCEPT.tsv; then W=$X/w timeout 300 python3 -B $C/session_kit/vtnortti.py $f 2>&1 | grep -v '^VTG_EXTRA' | sed "s/^$a\.new\.obj/$a.obj/" > $X/vtnortti_$a.txt; n=$(tail -1 $X/vtnortti_$a.txt)
    [ "$3" = write ] && [ "$n" = "GATE2 OK" ] && { mkdir -p $K/logs; cp $X/vt_$a.expected $X/vtnortti_$a.txt $K/logs/; }
    # the record may name one slot with a landed stand-in (slot 4, C_LISTDEL_1): then no other slot may be BAD
    if [ "$n" != "GATE2 OK" ] && grep -P "^$a\t" $K/VT_ACCEPT.tsv | grep -q "C_LISTDEL_1 replaces" && [ "$(grep -P '^\s*\d+ BAD |not found|LONGER' $X/vtnortti_$a.txt | grep -vcP '^\s*4 BAD (00c23620|00c23730|00c23840|00c23950|00c23990|00c2adf0|00c2af00) ')" = 0 ]; then n="GATE2 OK"; [ "$3" = write ] && { mkdir -p $K/logs; cp $X/vt_$a.expected $X/vtnortti_$a.txt $K/logs/; }; fi
    if [ "$n" = "GATE2 OK" ] && diff <(grep -vE '^\s*[0-9]+ OK ' $X/vt_$a.expected) <(grep -vE '^\s*[0-9]+ OK ' $K/logs/vt_$a.expected) > /dev/null; then echo "  $a recorded (VT_ACCEPT), every slot equal by vtnortti"; continue; fi; fi
  bad=$((bad+1)); echo "  $a $v: $(grep -E 'BAD|not found' $X/vt_$a.expected | head -3 | cut -c1-160 | tr '\n' ';')"; done; echo "class tables with the kit's name tables: $t objects, $bad bad"; [ $bad = 0 ]
