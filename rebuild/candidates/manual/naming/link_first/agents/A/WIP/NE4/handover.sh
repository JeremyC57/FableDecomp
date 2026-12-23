#!/bin/bash
# handover.sh KIT : (NE4) the builder's checks after PRECHECK_PASS and kit_tests, on the objects the builder kept in <kit>/_work/obj. Changes no tool and no tree file. Log: <kit>/logs/newself_scan.log
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/NE4.env; export WINEPREFIX=$S/wine/prefix2
T=$W/tools/decomp_pipeline/linux_lane/lane_tools; k=$1; K=$KITS/$k; O=$K/_work/obj; D=$L/ho_$k; rm -rf "$D"; mkdir -p $D/own_head
rows=$(cat $K/rows.txt | tr -d '\r'); n=0
for a in $rows; do mkdir -p $D/lv/${a:0:2}/${a:2:2}/$a; cp $O/$a.new.obj $D/lv/${a:0:2}/${a:2:2}/$a/$a.obj && cp $O/$a.head.obj $D/own_head/$a.obj && n=$((n+1)); done; echo "objects: $n of $(wc -w <<<"$rows")"
echo "== new-self scan"; (cd $W && CENSUS_CACHE=$S/census/cache timeout 5400 nice -n 10 python3 $T/coordinator/kit/strongdef_check.py $K $D $rows) > $K/logs/newself_scan.log 2>&1; echo "rc $?"; tail -6 $K/logs/newself_scan.log | cut -c1-300
echo "== call targets (gate step 4c)"; (cd $W && python3 -I $T/coordinator/kit/calltargets.py $K $D --exe "$FABLE_EXE") > $D/ct.txt 2>&1; grep "^BAD" $D/ct.txt | cut -c1-300 | head; tail -1 $D/ct.txt | cut -c1-300
echo "== slot names"; python3 $T/link_first/coordinator/slot_name_check.py $K 2>&1 | tail -3 | cut -c1-300
echo "== class tables (vtgate2, new against HEAD)"; t=0; b=0
for f in $O/*.new.obj; do a=$(basename $f .new.obj); [ "$(llvm-objdump -t $f | grep -cF '??_7')" -gt 0 ] || continue; t=$((t+1)); v=$(cd $W; python3 -B $T/coordinator/vtgate2.py $f 2>&1 | sed "s/$a\.new\.obj/O/"); [ "$(tail -1 <<<"$v")" = "GATE2 OK" ] && continue
  h=$(cd $W; python3 -B $T/coordinator/vtgate2.py $O/$a.head.obj 2>&1 | sed "s/$a\.head\.obj/O/"); [ "$v" = "$h" ] && r=same_as_HEAD || { r=DIFFERS; b=$((b+1)); }; echo "  $a $r | $(tr '\n' ';' <<<"$v" | cut -c1-200)"; done; echo "objects with a table: $t, not OK and different from HEAD: $b"
echo "== calls of every new object against self_symbols and the bindings (undefined names no landed row defines and no table binds)"
python3 - $K $O <<'P'
import sys,os,re,subprocess
K,O=sys.argv[1:3]; W=os.environ['W']; kn=set()
for p in (W+'/rebuild/oracles/self_symbols.tsv',K+'/SELF_SYMBOLS.tsv'):
    for l in open(p,encoding='utf-8',errors='replace'):
        q=l.rstrip('\n').split('\t'); kn|=set(x for x in q[1:2]+q[3:4])
for l in open(W+'/rebuild/oracles/reloc_bindings.tsv',encoding='utf-8',errors='replace'): kn.add(l.split('\t')[0])
for l in open(K+'/TABLE_CHANGES.tsv'): q=l.split('\t'); kn.add(q[1]) if len(q)>1 else 0
A=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x0',s); kn={A(x) for x in kn}; n=0
for r in open(K+'/rows.txt').read().split():
    u=[l.split()[-1] for l in subprocess.run(['llvm-nm','-u',O+'/'+r+'.new.obj'],capture_output=True,text=True).stdout.splitlines() if l.strip()]
    m=[x for x in u if A(x) not in kn and x!='__fltused']; n+=len(m)
    if m: print('  ',r,m[:4])
print('undefined names not found:',n)
P
echo "== files"; find $K -size +400k -not -path '*/_work/*' | sed 's/^/BIG /'; grep -rlE '__asm|\bnaked\b|\b_emit\b|volatile' $K/stage | sed 's/^/ASM? /'; tail -1 $K/logs/precheck.log; tail -1 $K/logs/kit_tests.log
