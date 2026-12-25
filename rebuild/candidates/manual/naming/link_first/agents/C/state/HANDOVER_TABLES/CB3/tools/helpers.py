# helpers.py KIT: strong external functions that a kit's stage sources define beside the row's own function, and every other landed row or stage file that defines the same name
import os,sys,re,glob
S,L,W=os.environ['S'],os.environ['L'],os.environ['W']; K=f"{S}/codex_review/kits/{sys.argv[1]}/stage"
PAT=re.compile(r'^(?:static\s+)?(?:void|int|bool|long|unsigned|float|[A-Z]\w+)[\w\s\*&:<>,]*?\b(\w+)\s*\([^;{}]*\)\s*(?:const)?\s*\{?\s*$',re.M)
def fn(t):
    r=set()
    for m in PAT.finditer(t):
        l=m.group(0); e=t[m.end():m.end()+3]
        if '::' in l.split('(')[0] or l.startswith('static') or not(l.rstrip().endswith('{') or '{' in e): continue
        r.add(m.group(1))
    return r
new={}
for d,_,F in os.walk(K):
    for f in F:
        if f.endswith('.cpp') and '/compiled/' in d+'/': 
            t=open(d+'/'+f,encoding='latin-1').read(); p=W+'/'+os.path.relpath(d+'/'+f,K); h=fn(open(p,encoding='latin-1').read()) if os.path.exists(p) else set()
            for n in fn(t): new.setdefault(n,[]).append((f[-12:-4],n in h))
print({n:v for n,v in new.items() if len(v)>1 or not v[0][1]})
