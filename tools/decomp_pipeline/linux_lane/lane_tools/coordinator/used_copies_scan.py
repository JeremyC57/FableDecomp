"""Which used copies of link_order_first.tsv does Fable.exe hold? S=scratch, OBJ=folder of ADDR.obj, OUT=result file; run in the repo root."""
import sys,os,struct,collections
S=os.environ['S']; W=os.getcwd()
sys.path.insert(0,os.path.join(os.path.dirname(os.path.abspath(__file__))))
import inretail as R
text=R.load_exe()
addr={}
for l in open(W+'/rebuild/oracles/self_symbols.tsv',encoding='utf-8'):
    p=l.rstrip('\n').split('\t')
    if len(p)>1 and len(p[0])==8: addr.setdefault(p[1],set()).add(int(p[0],16) if all(c in '0123456789abcdef' for c in p[0]) else 0)
pairs=[]
for l in open(W+'/rebuild/oracles/link_order_first.tsv',encoding='utf-8'):
    p=l.rstrip('\n').split('\t')
    if len(p)==5 and p[4]=='True': pairs.append(p)
byobj=collections.defaultdict(list)
for h,c,f,b,u in pairs: byobj[c].append((h,f,b))
cache={}
def find(code,masked):
    k=(bytes(0 if i in masked else x for i,x in enumerate(code)),frozenset(masked))
    if k in cache: return cache[k]
    runs=[];s=0
    for i in range(len(code)+1):
        if i==len(code) or i in masked:
            if i>s: runs.append((i-s,s))
            s=i+1
    if not runs: cache[k]=[]; return []
    n,o=max(runs); lit=code[o:o+n]; good=[i for i in range(len(code)) if i not in masked]; hits=[]
    for va,sec in text:
        p=sec.find(lit)
        while p>=0:
            b=p-o
            if b>=0 and b+len(code)<=len(sec) and all(sec[b+i]==code[i] for i in good): hits.append((va+b,sec[b:b+len(code)]))
            p=sec.find(lit,p+1)
    cache[k]=hits; return hits
out=open(os.environ['OUT'],'w'); out.write('home\tcopy_row\tfunction\tbehaviour\tresult\tplaces\n')
cnt=collections.Counter()
for c,L in sorted(byobj.items()):
    p=os.environ['OBJ']+'/%s.obj'%c
    want={f:(h,b) for h,f,b in L}
    if not os.path.exists(p):
        for f,(h,b) in want.items(): cnt['no object']+=1; out.write(f'{h}\t{c}\t{f}\t{b}\tno object\t\n')
        continue
    got={}
    for nm,code,rel in R.functions(p,''):
        if nm in want: got[nm]=(code,rel)
    for f,(h,b) in want.items():
        if f not in got: r='not in object of this morning';pl=''
        else:
            code,rel=got[f]; m={x for o,_,_ in rel for x in range(o,o+4)}; hits=find(code,m); calls=[(o,t) for o,ty,t in rel if ty==0x14]
            fit=[]
            for va,bb in hits:
                ok=True;unk=0
                for o,t in calls:
                    to=(va+o+4+struct.unpack_from('<i',bb,o)[0])&0xffffffff
                    if t in addr:
                        if to not in addr[t]: ok=False
                    else: unk+=1
                if ok: fit.append('%08x%s'%(va,'?' if unk else ''))
            home=int(h,16)
            if any(int(x[:8],16)==home for x in fit): r='equals the home now'
            elif fit: r='form in retail elsewhere, call targets fit'
            elif hits: r='shape only, call targets differ'
            else: r='not in retail'
            pl=','.join(fit[:4]) or ','.join('%08x'%v for v,_ in hits[:3])
        cnt[r]+=1; out.write(f'{h}\t{c}\t{f}\t{b}\t{r}\t{pl}\n')
print(cnt)
