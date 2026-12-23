# incl.py HEADERPATH OUT: transitive includers (by quoted path suffix) of a header: rows whose source or test reaches it. OUT: addr src|test|both
import re,sys,os,collections
H=sys.argv[1]; inc='rebuild/include'
R=re.compile(r'^[ \t]*#[ \t]*include[ \t]*[<"]([^">]+)[">]',re.M)
cache={}
def rd(p):
    if p not in cache:
        try: cache[p]=R.findall(open(p,encoding='utf-8',errors='replace').read())
        except OSError: cache[p]=None
    return cache[p]
def res(p,q):
    for b in (os.path.dirname(p),inc,'rebuild/tests',):
        c=os.path.normpath(os.path.join(b,q))
        if rd(c) is not None: return c
memo={}
def reach(p,st=()):
    if p==H: return True
    if p in memo: return memo[p]
    if p in st: return False
    r=False
    for q in rd(p) or ():
        c=res(p,q)
        if c and reach(c,st+(p,)): r=True;break
    if r or not st: memo[p]=r
    return r
ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); n=collections.Counter()
with open(sys.argv[2],'w') as o:
    for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
        kv=dict(re.findall(r"(\w+) = '([^']*)'",blk))
        if 'Address' not in kv: continue
        s=reach('rebuild/src/compiled/'+kv.get('Source','-')); t=reach('rebuild/tests/'+kv.get('TestSource','-'))
        if s or t: k='both' if s and t else 'src' if s else 'test'; n[k]+=1; o.write(kv['Address'].lower()+'\t'+k+'\n')
print(n)
