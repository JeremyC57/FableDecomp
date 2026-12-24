# emitcand.py: rows to compile: a constructor defined out of class, not inline, not a template, empty body, row file is not an include row; class has a landed constructor in another file that does not include this one
import os,re,glob,collections
W=os.environ['W']; L=os.environ['L']; C=collections.defaultdict(set); F={}
for l in open(W+'/rebuild/oracles/self_symbols.tsv'):
    q=l.split('\t')
    if q[1].startswith('??0'): C[q[1][3:].split('@@')[0].split('@')[0]].add(q[0])
T={}
for f in glob.glob(W+'/rebuild/src/compiled/*/*/*.cpp'): T[f[-12:-4]]=(f,open(f,encoding='latin1').read())
inc={a:(re.search(r'#include "\.\./src/compiled/[^"]*_([0-9a-f]{8})\.cpp"',t) or [None,None])[1] for a,(f,t) in T.items()}
for a,(f,t) in sorted(T.items()):
    if inc[a]: continue
    code=re.sub(r'//[^\n]*','',t)
    for m in re.finditer(r'(?m)^([^\n;{}#]*?)\b((?:\w+::)*)(\w+)::\3\s*\(([^{};]*?)\)\s*(:[^{};]*)?\{\s*\}',code):
        if re.search(r'inline|template|INLINE|<',m[1]): continue
        o=[x for x in C.get(m[3],()) if x!=a and inc.get(x)!=a]
        if o: print(a,m[2]+m[3],','.join(sorted(o)),'init' if m[5] else 'empty','note' if 'emitter' in t.lower() else '-',sep='\t')
