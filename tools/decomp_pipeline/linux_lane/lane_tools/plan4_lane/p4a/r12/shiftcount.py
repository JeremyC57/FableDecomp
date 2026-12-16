# shiftcount.py : R11d item 5 (no build). Every landed agree_pdb virtual row at a col-0 RTTI slot: TPI introducing slot of its method
# (hint class or an offset-0 base; Ego_r and FableWin agree) vs its retail slot. A class's chain is unshifted when every other such row
# in its vftable has delta 0; rows with delta != 0 in an unshifted chain are the count.
import json, collections, re
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
rec=json.load(open('rec.json'))
def ld(f):
    d=collections.defaultdict(lambda: collections.defaultdict(set))
    for l in open(f):
        c,m,vo,sl,p=l.rstrip('\n').split('\t'); d[c][m].add(int(sl))
    return d
E=ld('intro_egor.tsv'); F=ld('intro_fw.tsv')
bases={}
for l in open(S+'/wt_p4a12/ghidra_out/rtti_bases.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[0]!='typedesc': bases[q[1]]=[x.rpartition('@')[0] for x in (q[4].split(';') if len(q)>4 and q[4] else []) if x.endswith('@0')]
def tslots(P,cls,m):
    s=set()
    for c in [cls]+bases.get(cls,[]): s|=P.get(c,{}).get(m,set())
    return s
rows=[]
for l in open(S+'/p4a/tv/rtti.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[0]=='class' or q[4]!='0' or q[3]=='00646e45': continue
    cls,N,f=q[0],int(q[2]),q[3]
    r=rec.get(f) or {}
    if r.get('status')!='agree_pdb' or r.get('landed')!='y': continue
    nm=(r.get('names') or [''])[0]
    m=re.match(r'^\?([^?@][^@]*)@',nm)
    if not m: continue
    if not re.match(r'^\?[^@]+@(?:[^@]+@)+@[UME]',nm): continue   # virtual spellings only
    e=tslots(E,cls,m.group(1)); w=tslots(F,cls,m.group(1))
    if not e or not w: continue
    if N in e and N in w: d=0
    else:
        de=sorted(x-N for x in e); dw=sorted(x-N for x in w)
        d=de[0] if de==dw and len(de)==1 else None
    rows.append((cls,N,f,nm,d))
byc=collections.defaultdict(list)
for r in rows: byc[r[0]].append(r)
out=[]; chains=collections.Counter()
for c,rs in byc.items():
    for r in rs:
        others=[x for x in rs if x is not r]
        if others and all(x[4]==0 for x in others) and r[4]!=0: out.append(r)
    chains['unshifted' if all(x[4]==0 for x in rs) else ('mixed' if any(x[4]==0 for x in rs) else 'shifted')]+=1
seen=set(); uo=[]
for r in out:
    if r[2] in seen: continue
    seen.add(r[2]); uo.append(r)
with open('SHIFT_ODD.tsv','w') as o:
    for r in uo: o.write('%s\t%d\t%s\t%s\t%s\n'%r)
print(len(rows),'rows;',dict(chains),'classes; odd rows in otherwise-unshifted chains:',len(uo))
for r in uo[:40]: print(r)
# monotonic check: editor builds only add virtuals, so along a vftable the delta (TPI - retail) never decreases and never goes negative
odd2={}
for c,rs in byc.items():
    rs=sorted(rs,key=lambda x:x[1]); mx=0
    for r in rs:
        if r[4] is None: continue
        if r[4]<0 or r[4]<mx: odd2.setdefault(r[2],(c,)+r[1:])
        mx=max(mx,r[4])
with open('SHIFT_NONMONO.tsv','w') as o:
    for f,r in odd2.items(): o.write('\t'.join(map(str,r))+'\n')
print('non-monotonic / negative delta rows:',len(odd2), ' undetermined delta rows:',sum(1 for r in rows if r[4] is None))
for f,r in list(odd2.items())[:30]: print(r)
