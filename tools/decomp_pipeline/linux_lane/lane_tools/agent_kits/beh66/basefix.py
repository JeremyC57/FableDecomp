# basefix.py <src.cpp> <out.cpp> <kinds>: respell, inside the row-local model, the base-ctor declarations / calls to the PDB spellings.
# kinds: 'stand' -> CModeStandBase(CThing&) (??0CModeStandBase@@QAE@AAVCThing@@@Z); 'base' -> CTCCreatureModeManager::CModeBase(CThing&)
# (??0CModeBase@CTCCreatureModeManager@@QAE@AAVCThing@@@Z: the local `struct CModeBase` is declared nested in a local
# `class CTCCreatureModeManager` and a typedef keeps the row's other uses of the name). Prints what changed.
import sys,re
src,out,kinds=sys.argv[1],sys.argv[2],sys.argv[3].split(',')
t=open(src).read(); code,comments=t,None
log=[]
def sub(p,r,t,what):
    n=len(re.findall(p,t)); 
    if n: log.append(f'{what} x{n}')
    return re.sub(p,r,t)
names=[]
if 'stand' in kinds: names.append('CModeStandBase')
if 'base' in kinds: names.append('CModeBase')
lines=t.split('\n'); res=[]
for ln in lines:
    if ln.lstrip().startswith('//'): res.append(ln); continue
    body,sep,cm=ln.partition('//')
    for N in names:
        # declarations / definitions: (CThing* x) -> (CThing& x)
        body2=re.sub(r'(?<![\w~])'+N+r'\s*\(\s*(class\s+)?CThing\s*\*\s*(\w*)\s*\)',lambda m: f'{N}({m.group(1) or ""}CThing& {m.group(2)})'.replace('& )','&)'),body)
        if body2!=body: log.append(f'{N} decl'); body=body2; continue_calls=False
        # calls: N(&x) -> N(x); N(x) -> N(*x)   (not a declaration: no type token inside)
        body2=re.sub(r'(?<![\w~:])'+N+r'\s*\(\s*&\s*(\w+)\s*\)',lambda m: f'{N}({m.group(1)})',body)
        if body2!=body: log.append(f'{N} call &x->x'); body=body2
        else:
            body2=re.sub(r'(?<![\w~:])'+N+r'\s*\(\s*(?!CThing\b|const\b|class\b)([a-z_]\w*)\s*\)',lambda m: f'{N}(*{m.group(1)})',body)
            if body2!=body: log.append(f'{N} call x->*x'); body=body2
    res.append(body+sep+cm)
t='\n'.join(res)
if 'base' in kinds:
    m=re.search(r'^(\s*)struct CModeBase\s*(\{|:)',t,re.M)
    assert m,'no local struct CModeBase'
    i=t.index('{',m.start()); d=0; j=i
    while True:
        if t[j]=='{': d+=1
        elif t[j]=='}':
            d-=1
            if d==0: break
        j+=1
    k=t.index(';',j)+1
    head=t[m.start():i]
    t=t[:m.start()]+m.group(1)+'class CTCCreatureModeManager { public: struct CModeBase; };   // nesting only: CModeBase is CTCCreatureModeManager::CModeBase (Ego_r.pdb / FableWin.pdb)\n'+head.replace('struct CModeBase','struct CTCCreatureModeManager::CModeBase',1)+t[i:k]+'\ntypedef CTCCreatureModeManager::CModeBase CModeBase;'+t[k:]
    log.append('CModeBase nested')
open(out,'w').write(t)
print(src.split('/')[-1],'; '.join(log))
