# vtident.py KIT...: every "IDENTICAL to the copy in HEAD's object" of VT_ACCEPT.tsv against the two objects (bytes, called names)
import os,sys,re; L=os.environ['L']; sys.path[:0]=[os.environ['LT']+'/naming_batch']; import decl_check as DC
def g(p):
    s,y=DC.read(p); return {k[2]:(bytes(s[i]['raw']).rstrip(b'\x90\xcc'),[(o,y[j]['name'],t) for o,j,t in s[i]['rel']]) for k,i in DC._key(s).items() if isinstance(k[2],str) and k[1].startswith('.text')}
bad=0
for K in sys.argv[1:]:
    p=f"{os.environ['KITS']}/{K}/VT_ACCEPT.tsv"
    if not os.path.exists(p): print(K,'no VT_ACCEPT'); continue
    n=0
    for l in open(p).read().splitlines()[1:]:
        a,t=l.split('\t'); x,y=[g(f'{L}/b/{K}/_work/obj/{a}.{w}.obj') for w in('head','new')]
        for m in re.finditer(r"only the unit's own ([^;,]*?) copy differs from its home, IDENTICAL",t):
            for f in re.findall(r'\?\?_G\S+',m[1]):
                n+=1
                if x.get(f)!=y.get(f) or f not in y: print(K,a,f,'NOT identical'); bad+=1
    print(K,n,'claims checked')
sys.exit(bad>0)
