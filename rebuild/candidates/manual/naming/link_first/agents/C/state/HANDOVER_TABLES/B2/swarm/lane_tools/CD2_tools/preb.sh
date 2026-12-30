# preb.sh KIT: in wt_cd2 at origin/FullDecomp-C: the gate's pre-check (steps 0-3b, 8), then with the kit applied steps 4, 4c, 4d (step4.sh), 6b (strongdef_check.py) and 5 (pk_all part, by pk5.py elsewhere), before the kit goes to the gate queue
[ -e SCRATCH/lanes/CD2/nopreb/$1 ] && { rm -f SCRATCH/lanes/CD2/nopreb/$1; echo "PRE-CHECK LEFT OUT $1 (rows changed, build again)"; exit 0; }
source SCRATCH/lanes/CD2/cb.sh; cd $W; K=$1; D=$W/rebuild/candidates/manual/naming/link_first/agents/C/kits/$K
git checkout -q -- . ; git clean -fdq rebuild tools ghidra_out; git checkout -q --detach ${BASEREF:-origin/FullDecomp-C}; echo "base $(git rev-parse --short=10 HEAD)"; rm -rf $D; mkdir -p $D; (cd $KITS/$K && tar cf - .) | tar xf - -C $D; OUT=$L/runb_$K; rm -rf $OUT
LAND_PRE=1 nice -n 10 bash $D/land_check.sh $OUT > $L/$K.preb.txt 2>&1; tail -2 $L/$K.preb.txt
if grep -q PRECHECK_PASS $L/$K.preb.txt; then rm -rf $L/st4b_$K; export S L W KITS FABLE_EXE; nice -n 10 bash $L/tools/step4.sh $K $L/st4b_$K | cut -c1-300
 mkdir -p $L/st4b_$K/own_head; for a in $(tail -n +2 $D/OWNERS.tsv | cut -f1); do cp $L/b/$K/_work/obj/$a.head.obj $L/st4b_$K/own_head/$a.obj; done; cp $D/rows.txt $L/st4b_$K/rows.txt
 CENSUS_CACHE=$S/census/cache nice -n 10 python3 $LT/coordinator/kit/strongdef_check.py $D $L/st4b_$K $(cat $D/rows.txt) > $L/$K.sd.txt 2>&1; echo "6b rc $?"; tail -n 14 $L/$K.sd.txt | cut -c1-330; mkdir -p $L/keep_$K; cp $L/st4b_$K/OUTSIDE_COPIES.txt $L/keep_$K/ 2>/dev/null; nice -n 10 bash $L/tools/step7b.sh $K $L/st4b_$K 2>&1 | grep -v "^COMDAT" | cut -c1-300 | tail -12; nice -n 10 python3 $LT/link_first/coordinator/kit_tests.py $K > $KITS/$K/logs/kit_tests.log 2>&1; tail -1 $KITS/$K/logs/kit_tests.log; else grep -v "^step" $L/$K.preb.txt | tail -12 | cut -c1-300; fi
grep -q ', 0 clashes,' $L/$K.sd.txt || echo "STOP step 6b: clashes not 0 (brief point 10)"
if [ ! -e $L/in/$K/DIFFCOPY_OK.txt ]; then grep -q ' 0 pre-existing outside copies listed' $L/$K.sd.txt || echo "STOP step 6b: outside copies not 0 (brief point 11)"
else python3 - $L/in/$K/DIFFCOPY_OK.txt $L/$K.sd.txt $L/st4b_$K <<'P' && cp $L/in/$K/DIFFCOPY_OK.txt $KITS/$K/ || echo "STOP step 6b: outside copies are not exactly those of DIFFCOPY_OK.txt (brief point 11)"
# the reviewed list of the kit's input: one line "- home 0xHOME SYMBOL: 0xROW, N bytes" for each unreferenced copy that is the row's own at HEAD; nothing else passes
import re,sys
ok,sd,st=sys.argv[1:]; bad=[]; have=[]; rd=lambda p:open(p,encoding='utf-8').read()
want=[l for l in rd(ok).split('\n') if l.startswith('-')]
n=re.findall(r' (\d+) pre-existing outside copies listed',rd(sd)); lines=[l for l in rd(st+'/OUTSIDE_COPIES.txt').split('\n') if l]
if n!=[str(len(lines))]: bad.append('6b counts %s, OUTSIDE_COPIES.txt has %d lines'%(n,len(lines)))
for l in lines:
    m=re.fullmatch(r"OUTSIDE\t0x(\w{8}) (?:new self|selection 1 -> 2) \(pickany\) v 0x(\w{8}) \(pickany\): (\S+) \[comdat_cmp DIFFERENT from the home; IDENTICAL to 0x(\w{8})'s own copy at HEAD: pre-existing, listed; unreferenced\]",l)
    if not m or m[2]!=m[4]: bad.append('not an unreferenced copy of HEAD: '+l[:200]); continue
    c=rd('%s/COMDAT_CMP_head_%s_%s.txt'%(st,m[1].lower(),m[2].lower())); z=re.search(r'^size\t(\d+)\t\1\tsame$',c,re.M)
    if not z or c.split()[-1]!='IDENTICAL' or re.search(r'\tDIFF$',c,re.M): bad.append('comparison with HEAD: '+l[:200]); continue
    have.append('- home 0x%s %s: 0x%s, %s bytes'%(m[1],m[3],m[2],z[1]))
bad+=['listed, not there: '+x for x in sorted(want) if want.count(x)>have.count(x)]+['there, not listed: '+x for x in have if have.count(x)>want.count(x)]
print('6b outside copies: %d, listed %d, %d not right'%(len(lines),len(want),len(bad)),*bad[:12],sep='\n  '); sys.exit(bool(bad))
P
fi
# step 3d (kit/orphan_check.py) with the kit applied: landed objects outside the kit that still define or use a name whose address the kit removes
O3=$L/orph_$K; rm -rf $O3; mkdir -p $O3; git show HEAD:rebuild/oracles/self_symbols.tsv > $O3/self_head.tsv; git show HEAD:rebuild/oracles/reloc_bindings.tsv > $O3/rb_head.tsv
if git diff --quiet HEAD -- rebuild/oracles/reloc_bindings.tsv rebuild/oracles/self_symbols.tsv; then echo "STOP step 3d: the tables of the kit are not applied"; else
ORPHAN_JOBS=2 ORPHAN_CACHE=$L/orphan_cache nice -n 12 python3 $LT/coordinator/kit/orphan_check.py ${D#$W/} $O3 $O3/self_head.tsv $O3/rb_head.tsv $(cat $D/rows.txt) $(tail -n +2 $D/OWNERS.tsv | cut -f1) > $O3/ORPHAN.txt 2>&1; orc=$?; tail -4 $O3/ORPHAN.txt | cut -c1-300
[ $orc = 0 ] && echo "3d OK: $(wc -l < $O3/ORPHAN_SYMBOLS.txt) names removed, no orphan" || { grep -P '\t(ORPHAN|COMPILE_FAIL|booked, shape DIFFERENT)$' $O3/ORPHANS.tsv | cut -c1-250 | head -40; echo "STOP step 3d: orphaned spellings"; }; rm -rf $O3/orphan; fi
git checkout -q -- . ; git clean -fdq rebuild tools ghidra_out; echo PREBDONE $K
