"""units.py FOLDER: thin rows of one unit must include the same file: rows whose include chains end in one row file but start at different ones make two objects in the owner link (step 7b), and a strong function of the file clashes. Prints UNIT lines; exit 1 if any."""
import os,re,sys,glob
L=os.environ['L']; F=sys.argv[1]; H=glob.glob(L+'/v12/one03/kt/head_*')[0]+'/rebuild/src/compiled/'; D=L+'/v12/%s/src/'%F; rows=set(open(L+'/v12/%s/all.lst'%F).read().split())
R=re.compile(r'^\s*#\s*include\s+"[^"]*src/compiled/([^"]+_([0-9a-f]{8})\.cpp)"',re.M)
def inc(a,p):
    f=D+a+'.cpp' if a in rows else H+p
    m=R.findall(open(f,encoding='latin-1').read()) if os.path.exists(f) else []
    return m[0] if len(m)==1 else None
G={}
for a in sorted(rows):
    c=[a]; x=inc(a,'')
    while x and x[1] not in c: c.append(x[1]); x=inc(x[1],x[0])
    if len(c)>1: G.setdefault(c[-1],[]).append(c)
bad=0
for r,cs in G.items():
    if len({c[1] for c in cs if c[1] not in rows})>1 or (r not in rows and any(len(c)>2 and c[1] not in rows for c in cs) and len(cs)>1): bad+=1; print('UNIT',r,' ; '.join('>'.join(c) for c in cs))
print('#',F,len(rows),'rows',len(G),'units with thin rows',bad,'to look at'); sys.exit(bad>0)
