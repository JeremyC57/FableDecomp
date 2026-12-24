"""Which used copies of link_order_first.tsv does Fable.exe hold? S=scratch, OBJ=folder of ADDR.obj, OUT=result file; run in the repo root.
Second part (2026-12-24): every other pick-any copy of every object in OBJ. The list holds only pairs that stood in the wrong order when it was made, and only
functions whose home a table named. Homes here: reloc_bindings.tsv, self_symbols.tsv, the Leaf lines (a ??_G copy also under its ??_E name), else the slot of
Fable.exe's class table (pk_all.class_table_homes; behaviour column "class table"). A used copy without any of these gets the result "not looked up" and home "-",
the unused ones are counted: nothing is left out in silence. ROWS=file with row addresses limits both parts to these objects."""
import sys,os,struct,collections
S=os.environ['S']; W=os.getcwd()
sys.path.insert(0,os.path.join(os.path.dirname(os.path.abspath(__file__))))
import inretail as R
os.environ.setdefault('FABLE_ROOT',W); sys.path.insert(0,os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','pk_all'))
import pk_all as P
text=R.load_exe()
addr={}
for l in open(W+'/rebuild/oracles/self_symbols.tsv',encoding='utf-8'):
    p=l.rstrip('\n').split('\t')
    if len(p)>1 and len(p[0])==8: addr.setdefault(p[1],set()).add(int(p[0],16) if all(c in '0123456789abcdef' for c in p[0]) else 0)
pairs=[]
for l in open(W+'/rebuild/oracles/link_order_first.tsv',encoding='utf-8'):
    p=l.rstrip('\n').split('\t')
    if len(p)==5 and (p[4]=='True' or p[2][:4]=='??_G' and p[4]!='-'): pairs.append(p)   # no code names a ??_G copy: class tables name the weak ??_E
only={l.split()[0].lower() for l in open(os.environ['ROWS']) if l.strip()} if os.environ.get('ROWS') else None
if only: pairs=[p for p in pairs if p[1] in only]
byobj=collections.defaultdict(list)
for h,c,f,b,u in pairs: byobj[c].append((h,f,b))
cache={}; BAD=(struct.error,ValueError,IndexError)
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
def judge(code,rel,homes):
    m={x for o,_,_ in rel for x in range(o,o+4)}; hits=find(code,m); calls=[(o,t) for o,ty,t in rel if ty==0x14]
    fit=[]
    for va,bb in hits:
        ok=True;unk=0
        for o,t in calls:
            to=(va+o+4+struct.unpack_from('<i',bb,o)[0])&0xffffffff
            if t in addr:
                if to not in addr[t]: ok=False
            else: unk+=1
        if ok: fit.append('%08x%s'%(va,'?' if unk else ''))
    if any(int(x[:8],16) in homes for x in fit): r='equals the home now'
    elif fit: r='form in retail elsewhere, call targets fit'
    elif hits: r='shape only, call targets differ'
    else: r='not in retail'
    return r,','.join(fit[:4]) or ','.join('%08x'%v for v,_ in hits[:3])
out=open(os.environ['OUT'],'w'); out.write('home\tcopy_row\tfunction\tbehaviour\tresult\tplaces\n')
cnt=collections.Counter()
for c,L in sorted(byobj.items()):
    p=os.environ['OBJ']+'/%s.obj'%c
    want={f:(h,b) for h,f,b in L}
    if not os.path.exists(p):
        for f,(h,b) in want.items(): cnt['no object']+=1; out.write(f'{h}\t{c}\t{f}\t{b}\tno object\t\n')
        continue
    got={}
    try: got={nm:(code,rel) for nm,code,rel in R.functions(p,'') if nm in want}
    except BAD:                                                   # an empty or cut object (a failed compile): each pair of the row keeps its line
        for f,(h,b) in want.items(): cnt['object not readable']+=1; out.write(f'{h}\t{c}\t{f}\t{b}\tobject not readable\t\n')
        continue
    for f,(h,b) in want.items():
        if f not in got: r='not in object of this morning';pl=''
        else:
            code,rel=got[f]; r,pl=judge(code,rel,{int(h,16)})
        cnt[r]+=1; out.write(f'{h}\t{c}\t{f}\t{b}\t{r}\t{pl}\n')
# second part: the copies that are not in the list
listed={(c,f) for h,c,f,b,u in pairs}; btab,ctab,_=P.tables(); cnt2=collections.Counter()
def named(f):
    g='??_E'+f[4:] if f[:4]=='??_G' else f
    return btab.get(f,set())|ctab.get(f,set())|btab.get(g,set())|ctab.get(g,set())
def used(f,syms,secs,relocs):                                     # is there a reference from another section, a weak ??_E included?
    al={s['name'] for s in syms.values() if 'tag' in s and syms.get(s['tag'],{}).get('name')==f}|{f}; me={s['sec'] for s in syms.values() if s['name']==f}
    return any(n in al for k in range(1,len(secs)) if k not in me and secs[k]['name'][:6]!='.debug' for _,n,_ in relocs(k))
for o in sorted(os.listdir(os.environ['OBJ'])):
    c=o[:-4]
    if o[-4:]!='.obj' or only and c not in only: continue
    path=os.environ['OBJ']+'/'+o; tab=None; code_of={}
    try: syms,secs,raw,relocs=P.coff(path)
    except BAD: cnt2['object not readable']+=1; out.write(f'-\t{c}\t-\t-\tobject not readable\t\n'); print('object not readable (a failed compile?):',o); continue
    copies=[]
    for f,(s,a,e,k) in P.functions(syms,secs).items():
        if P.kind_of(secs,s,k)!='pickany' or (c,f) in listed: continue
        if P.tu_local(f,k): cnt2['per-file name, not compared']+=1
        else: copies.append(f)
    if copies:
        for f,code,rel in R.functions(path,''): code_of[f]=(code,rel)
    for f in copies:
        at=named(f); b='-'
        if not at:
            if tab is None: tab=P.class_table_homes(syms,secs,relocs,btab,ctab)
            at=tab.get(f,set()); b='class table'
        if int(c,16) in at: continue                              # the row's own function
        if not at and not used(f,syms,secs,relocs): cnt2['not looked up, unused']+=1; continue
        if not at: cnt2['not looked up']+=1; out.write(f'-\t{c}\t{f}\t-\tnot looked up\t\n'); continue
        r,pl=judge(*code_of[f],at); cnt2[(b,r)]+=1
        if r!='equals the home now': out.write(f'{"%08x"%min(at)}\t{c}\t{f}\t{b}\t{r}\t{pl}\n')
print(cnt); print('not in the list:',cnt2)
