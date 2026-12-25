# ownlink.sh KIT: gate step 7b before the sha: links the kit's new objects (nd/KIT/n of newdiff.sh, one object per unit after OPTION_S.tsv) and HEAD's (b/KIT/_work/obj/*.head.obj);
# prints the symbols defined twice that HEAD does not define twice
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/e.sh; export FABLE_EXE; K=$1; O=$L/ol/$K; mkdir -p $O; ls $L/b/$K/_work/obj/*.new.obj | sed 's/.*\///; s/.new.obj//' > $O/rows; KITS=$S/codex_review/kits; P=$KITS/$K/OPTION_S.tsv
python3 - $K $O $L $P > $O/on.txt <<'P'
import sys,os
K,O,L,P=sys.argv[1:]; par=dict(l.split('\t')[:2] for l in open(P).read().splitlines()[1:] if l.strip()) if os.path.exists(P) else {}
R=[r.strip() for r in open(O+'/rows') if r.strip()]; S=set(R); seen=set()
def root(a):
    on={a}
    while a in par and par[a] not in on: a=par[a]; on.add(a)
    return a
for a in R:
    k=root(a)
    if k in seen: continue
    seen.add(k); print(f'{L}/b/{K}/_work/obj/{a}.new.obj')
P
[ -d $L/b/$K/_work/obj ] && ls $L/b/$K/_work/obj/*.head.obj > $O/oh.txt
for x in on oh; do rm -rf $O/lnk_$x; python3 -I $LT/c32x/work/lnk.py $O/lnk_$x $(cat $O/$x.txt) > /dev/null 2>&1; grep LNK2005 $O/lnk_$x/link.log | grep -o "(?[^)]*)\|(??[^ ]*)" | sort -u > $O/$x.dup; rm -rf $O/lnk_$x; done
echo "OWNLINK $K: $(wc -l < $O/on.txt) objects, defined twice $(wc -l < $O/on.dup), HEAD $(wc -l < $O/oh.dup), gained $(comm -23 $O/on.dup $O/oh.dup | wc -l)"; comm -23 $O/on.dup $O/oh.dup
