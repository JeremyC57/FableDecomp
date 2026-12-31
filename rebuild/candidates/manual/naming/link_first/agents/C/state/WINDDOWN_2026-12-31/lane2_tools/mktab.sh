# mktab.sh KIT WORKDIR ROWFILE RENAMES(addr=new) PAIRS PATCH [PKDEBT] : class table kit (renames, callee pairs, shared headers)
# An unwind row without a function of its own passes in three cases: the kit renames its parent; extra/KIT/SELF_ADD.tsv lists it; or its own line stands in self_symbols.tsv at HEAD with the parent's exact name and Unwind@<address>, the parent is in the kit and keeps its name (main, 2026-12-31, C_ONE_14).
source ${CB2_ENV:-/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh}; cd $W
K=$1; D=$2; rm -rf $D; mkdir -p $D
git checkout -q -- rebuild; [ -z "$(git status --porcelain -- rebuild)" ] || { echo dirty; exit 1; }
# new shared headers of the patch: a throwaway local commit in this worktree while the kit is built (main's rule), dropped at the end; FILES.tsv gets their `add` lines
BASE=$(git rev-parse HEAD); trap 'git checkout -q -f --detach $BASE' EXIT; NEWF=$(git apply --summary $6 | sed -n 's/^ create mode [0-9]* //p'); PX=()
if [ -n "$NEWF" ]; then
  for f in $NEWF; do case $f in rebuild/include/engine/*.h|rebuild/include/libpk/*.h|rebuild/include/stlport/fable_*.h) ;; *) echo "new file not a header: $f"; exit 1;; esac; [ -e $f ] && { echo "exists: $f"; exit 1; }; PX+=(--exclude=$f); git apply --include=$f $6 || exit 1; git add $f; done
  git -c user.name=builder -c user.email=builder@localhost commit -q -m "throwaway: new headers of $K (local, never pushed)" || exit 1; echo "new headers: $NEWF"
fi
# changed CompilerFlags (brief, main 2026-12-23): one throwaway local commit with only these catalog lines, dropped with the headers' one; CATALOG_EDITS.tsv stands beside KIT.tsv
CE=$L/extra/$K/CATALOG_EDITS.tsv
for f in HOME_CHANGE.tsv NUMBER_SYMBOL.tsv TEXT_SITE.tsv LEAFEQ_SITE.tsv; do [ -f $L/extra/$K/$f ] && cp $L/extra/$K/$f $D/; done   # author files beside KIT.tsv, read by respell_batch.py
if [ -f $CE ] && grep -qP '^[0-9a-f]{8}\tCompilerFlags\t' $CE; then
  cp $CE $D/CATALOG_EDITS.tsv
  python3 - $CE <<'PY' || exit 1
import sys,re
p='rebuild/build_candidates.ps1'; b=open(p,'rb').read()
for l in open(sys.argv[1]):
    q=l.rstrip('\n').split('\t')
    if len(q)<4 or q[1]!='CompilerFlags': continue
    i=b.index(b"Address = '%s'"%q[0].encode()); e=b.index(b'\n    }',i); blk=b[i:e]; m=re.search(rb"\r?\n        CompilerFlags = '([^']*)'",blk)
    assert (m.group(1).decode() if m else '-')==q[2],(q,m)
    nl=b'\r\n' if b'\r\n' in blk else b'\n'; new=b"        CompilerFlags = '%s'"%q[3].encode()
    if m: blk=blk[:m.start()]+(nl+new if q[3]!='-' else b'')+blk[m.end():]
    else: j=blk.index(b'        PassPattern'); blk=blk[:j]+new+nl+blk[j:]
    b=b[:i]+blk+b[e:]; print('flags',q[0],q[3])
open(p,'wb').write(b)
PY
  git diff --stat -- rebuild/build_candidates.ps1 | cat; git add rebuild/build_candidates.ps1; git -c user.name=builder -c user.email=builder@localhost commit -q -m "throwaway: catalog flags of $K (local, never pushed)" || exit 1
fi
python3 - $D $K $3 $4 $5 <<'PY'
import sys,os
sys.path.insert(0,os.environ['LT']+'/naming_batch'); import census_pairs as CP
import re; NA=lambda q:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',q)
D,K,rf,ren,pf=sys.argv[1:]; rows=open(rf).read().split(); N=dict(l.strip().split('=',1) for l in open(ren) if l.strip()); HS={q[0]:q[1] for q in (l.split('\t') for l in open('rebuild/oracles/self_symbols.tsv',errors='replace')) if len(q)>2}
HT={q[0]:(q[1],q[3]) for q in (l.rstrip('\n').split('\t') for l in open('rebuild/oracles/self_symbols.tsv',errors='replace')) if len(q)>3}
ent=CP.catalog('.'); P,m=CP.pairs('.',os.environ['CENSUS_CACHE'],addrs=set(rows),ent=ent); assert not m,m
with open(D+'/%s.tsv'%K,'w') as f, open(D+'/HAND.tsv','w') as h:
    f.write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n'); h.write('owner\told\tnew\ttarget\n')
    for a in rows:
        s=P[a+'#self']
        if not s:   # 2026-12-29 (C_NTEXT_10): an unwind row has no function of its own; when the kit renames its parent, respell_batch.py (unwind_self) gives it the parent's name without a line here. Every other row without a name stops as before
            m=re.match(r'// EH (?:unwind )?funclet @ 0x%s of .*\(parent @ 0x([0-9a-f]{8})\)'%a,open('rebuild/src/compiled/'+ent[a]['Source'],errors='replace').read(),re.I); q=m and m[1].lower()
            # main, 2026-12-30 (C_WCURE_13): the parent keeps its name. Only a row that extra/KIT/SELF_ADD.tsv lists with its exact address and the whole name of its parent (at HEAD, and in the row's own Leaf line); nothing else is excused
            sf=os.environ['L']+'/extra/%s/SELF_ADD.tsv'%K; sa={x[0]:x[1] for x in (l.rstrip('\n').split('\t') for l in open(sf)) if len(x)==4 and x[3]=='Unwind@'+x[0]} if os.path.exists(sf) else {}
            if a in sa:
                lf=re.search(r'(?m)^// Leaf:\s*(\S+)',open('rebuild/src/compiled/'+ent[a]['Source'],errors='replace').read()); assert q and q in rows and a not in N and N.get(q,P[q+'#self'])==P[q+'#self'] and sa[a]==P[q+'#self'] and lf and lf[1]==sa[a],(a,q,sa[a]); print('unwind row',a,'stays with its parent',q); continue
            if HT.get(a)==(P.get(q+'#self'),'Unwind@'+a) and q in rows and a not in N and N.get(q,P[q+'#self'])==P[q+'#self']: print('unwind row',a,'has its line at HEAD, parent',q,'keeps its name'); continue   # main, 2026-12-31 (C_ONE_14)
            assert q and q in rows and N.get(q,P[q+'#self'])!=P[q+'#self'] and HS.get(a)==P[q+'#self'] and a not in N,a; print('unwind row',a,'follows its parent',q); continue
        n=N.get(a) or (HS.get(a) if '?A0x' in s and HS.get(a) and NA(HS[a])==NA(s) else s)   # an unnamed namespace: the landed hash, never the one of HEAD's object in this tree
        if s!=n and NA(s)==NA(n): s=n   # only the ?A0x hash differs: one name (respell_batch's identity line), no rename; the gate's step 3b would find the row's own table line (C_SUMMONER_1, 2026-12-25)
        f.write('\t'.join((a,'CB2','self','self','hand_port',n,a,''))+'\n'); h.write('\t'.join((a,s,n,a))+'\n')
    ts={(q[0],q[2],q[3]) for q in (l.rstrip('\n').split('\t') for l in open(D+'/TEXT_SITE.tsv')) if len(q)==4} if os.path.exists(D+'/TEXT_SITE.tsv') else set()   # a place of TEXT_SITE.tsv is no row-wide pair
    for l in open(pf):
        q=l.rstrip('\n').split('\t')
        if l.strip() and tuple(q[:3]) not in ts: h.write(l.rstrip('\n')+'\n')
PY
[ $? = 0 ] || exit 1
RB=$LT/naming_batch/respell_batch.py
nice -n 10 python3 $RB prep $D/$K.tsv $D/$K --cache $CENSUS_CACHE || exit 1
git apply "${PX[@]}" $6 || exit 1
nice -n 10 python3 $RB build $D/$K.tsv $D/$K --hand $D/HAND.tsv --kit-id $K --cache $CENSUS_CACHE --headers $([ -f $L/extra/$K/MODEL.tsv ] && echo --model $L/extra/$K/MODEL.tsv) ${7:+--pk-debt $7} $([ -f $L/extra/$K/DIFFCOPY_REF.tsv ] && echo --harmless $L/extra/$K) || exit 1
for f in $NEWF; do
  mkdir -p $(dirname $D/$K/stage/$f); git show HEAD:$f > $D/$K/stage/$f
  printf '%s\t%s\t%s\tstage/%s\tadd\t\n' $f $(sha1sum < $D/$K/stage/$f | cut -d' ' -f1) $(wc -l < $D/$K/stage/$f) $f >> $D/$K/FILES.tsv
done
