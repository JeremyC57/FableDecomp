# orph.sh KIT [KITFOLDER]: gate step 3d BEFORE the build, without a tree of its own: every name that the kit takes away (old column of RENAMED.tsv, deletes and replaces of TABLE_CHANGES.tsv, the HEAD
# self name of each row whose self name changes) that no other table line keeps, against all landed objects outside the kit, with the gate's own orphan_check.py --symbols on HEAD (wt_coord, read only).
# Own PP_CACHE; the symbol cache is a folder of links to the shared one, so nothing is written there. Ends "outside definers N, outside users N".
S=/tmp/claude-0/s/912842151751/scratchpad; source $S/wine/env.sh >/dev/null 2>&1; S=/tmp/claude-0/s/912842151751/scratchpad; K=$1; KD=${2:-$S/codex_review/kits/$K}; O=$S/swarm/names1/orph/$K; export S PP_CACHE=$S/pp_cache_links_n1 ORPHAN_CACHE=$S/swarm/names1/orph/cache ORPHAN_JOBS=2 PYTHONDONTWRITEBYTECODE=1
export W=$S/wt_coord; export FABLE_ROOT=$W FABLE_REPO=$W FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe"; mkdir -p $O; [ -d $ORPHAN_CACHE ] || cp -rs $S/orphan_cache $ORPHAN_CACHE; cd $W
[ -f "$KD/RENAMED.tsv" ] || { echo "NOT MEASURED: no RENAMED.tsv in $KD (a draft folder; only a packed kit has the list of the names it takes away)"; exit 1; }   # main, 2026-12-31: C_ONE_13's draft folder gave "outside definers 0", its packed kit 2
python3 - $KD $O <<'P'
import sys,re,os
KD,O=sys.argv[1:]; W='rebuild/oracles/'; rd=lambda p:[l.rstrip('\n').split('\t') for l in open(p,encoding='latin1')] if os.path.exists(p) else []
rows=set(open(KD+'/rows.txt').read().split()); NA=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
hs={}
for q in rd(W+'self_symbols.tsv'): hs[q[0]]=q[1]
gone=set(); why={}
def g(n,w): gone.add(NA(n)); why.setdefault(NA(n),w)
for q in rd(KD+'/RENAMED.tsv')[1:]: g(q[0],'RENAMED '+q[1])
dele=set()
for q in rd(KD+'/TABLE_CHANGES.tsv')[1:]:
    if q[0] in('delete','replace'): g(q[1],q[0]+' '+q[2]); dele.add((NA(q[1]),q[2],q[3]))
new={}
for q in rd(KD+'/SELF_SYMBOLS.tsv'): new[q[0]]=q[1]
for a,n in new.items():
    if a in hs and NA(hs[a])!=NA(n): g(hs[a],'self '+a)
keep={}
for a,n in hs.items():
    if a not in new and NA(n) in gone: keep.setdefault(NA(n),set()).add('self '+a)
for a,n in new.items():
    if NA(n) in gone: keep.setdefault(NA(n),set()).add('new self '+a)
for q in rd(W+'reloc_bindings.tsv')[1:]:
    if len(q)>2 and NA(q[0]) in gone and (NA(q[0]),q[1],q[2]) not in dele: keep.setdefault(NA(q[0]),set()).add('line %s %s'%(q[1],q[2]))
for q in rd(KD+'/TABLE_CHANGES.tsv')[1:]:
    if q[0]=='add' and NA(q[1]) in gone: keep.setdefault(NA(q[1]),set()).add('added line %s %s'%(q[2],q[3]))
open(O+'/names','w').write(''.join(x+'\n' for x in sorted(gone))); print('names taken away',len(gone),'of them still with an address by another line',len(keep))
for n in sorted(keep): print('  KEEPS',n[:110],sorted(keep[n])[:3])
open(O+'/keep','w').write(''.join(x+'\n' for x in sorted(keep)))
P
nice -n 19 python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/orphan_check.py --symbols $O/names $K $O - - $(cat $KD/rows.txt) > $O/log 2>&1; echo "rc $?"; grep -v "^  " $O/log | cut -c1-240
python3 - $O <<'P'
import sys
O=sys.argv[1]; k=set(open(O+'/keep').read().split('\n')); r=[l.rstrip('\n').split('\t') for l in open(O+'/ORPHANS.tsv',encoding='latin1')][1:]; b=[x for x in r if x[0] not in k]
for x in b: print('OUTSIDE',x[1],x[2],x[0][:150])
print('names that keep an address: definers and users outside (no stop)',len(r)-len(b)); print('outside definers %d, outside users %d, failed compiles %d'%(sum(x[2]=='defines' for x in b),sum(x[2]=='references' for x in b),sum(x[3]=='COMPILE_FAIL' for x in b)))
P
