# emitpairs.py: landed rows whose source defines a constructor out of class, not inline and not a template, with an empty body (initialisers allowed), and whose object
# (orphan cache) defines the name that another landed row has as its own function: two strong definitions. Output: row, own name, class, constructor's landed address, 'init' when the empty body has an initialiser list, name
import os,re,glob,pickle,collections
W=os.environ['W']; L=os.environ['L']; hit,own=pickle.load(open(L+'/v12/hit.pkl','rb')); H=collections.defaultdict(list)
for a,k,s,A in hit: H[a].append((s,A))
out=[]
for f in sorted(glob.glob(W+'/rebuild/src/compiled/*/*/*.cpp')):
    a=f[-12:-4]
    if a not in H: continue
    code=re.sub(r'//[^\n]*','',open(f,encoding='latin1').read())
    for m in re.finditer(r'(?m)^([^\n;{}#]*?)\b((?:\w+::)*)(\w+)::\3\s*\(([^{};]*?)\)\s*(:[^{};]*)?\{\s*\}',code):
        pre=m[1]
        if re.search(r'inline|template|INLINE|<',pre): continue
        cl=(m[2]+m[3]).split('::'); key='??0'+'@'.join(reversed(cl))+'@'
        for s,A in H[a]:
            n=s[3:].split('@@')[0]
            if n.split('@')[0]==m[3] : out.append((a,own.get(a,''),m[2]+m[3],'/'.join(A),'init' if m[5] else 'empty',s,' '.join(m[4].split())))
out=sorted(set(out)); 
for r in out: print('\t'.join(r))
