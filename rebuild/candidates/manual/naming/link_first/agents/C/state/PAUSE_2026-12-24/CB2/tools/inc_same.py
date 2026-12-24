"""inc_same.py CMPDIR HEADER.. [-ROW..]: every row that includes one of the headers (transitively) compiled at HEAD and with the trial tree: all code, data and relocations equal? -ROW: skip (a row of the kit)"""
import sys,os,re,glob,subprocess,concurrent.futures as cf
assert not os.path.isdir(sys.argv[1]) or not os.listdir(sys.argv[1]), "inc_same.py starts from an empty folder"
D=sys.argv[1]; hs=[x for x in sys.argv[2:] if x[0]!='-']; skip={x[1:] for x in sys.argv[2:] if x[0]=='-'}; sys.argv=[sys.argv[0],D]; sys.path.insert(0,os.environ['L']+'/tools')
import cmpcopies as C
want=set(hs); 
while 1:
    r=subprocess.run(['grep','-rlE','include "engine/(%s)"'%'|'.join(re.escape(h) for h in want),'rebuild/include','rebuild/src/compiled'],capture_output=True,text=True).stdout.split()
    n={os.path.basename(x) for x in r if x.endswith('.h')}|want
    if n==want: break
    want=n
rows=sorted({m.group(1) for x in r for m in [re.search(r'_([0-9a-f]{8})\.cpp$',x)] if m}-skip)
def f(a):
    if a not in C.ent: return a,'not in catalog'
    h,n=C.cc(a,'head'),C.cc(a,'new')
    if not h or not n: return a,'COMPILE'
    H,Q=C.sect(h),C.sect(n); k=lambda d:{x:(v[0],v[3],v[4]) for x,v in d.items() if not x[1].startswith('.debug')}
    H,Q=k(H),k(Q); d=[x for x in set(H)|set(Q) if H.get(x)!=Q.get(x)]
    return a,('same' if not d else 'DIFF '+' ; '.join(str(x[2])[:90]+('' if x in H and x in Q else (' gone' if x in H else ' new')) for x in d[:6]))
print('headers',sorted(want),'rows',len(rows)); bad=0
with cf.ThreadPoolExecutor(2) as ex:
    for a,s in ex.map(f,rows):
        if s!='same': bad+=1; print(a,s,flush=True)
print('same',len(rows)-bad,'not same',bad)
