import sys,re,collections as C,pickle;sys.path.insert(0,'.')
from conf import *
D=naming();s,t=index();R=[l.split('\t') for l in open('HOW.tsv',errors='surrogateescape').read().split('\n')[1:] if l]
def op(m):
    x=re.match(r'\?\?\$(\w+)@',m) or re.match(r'\?(\w+)@\?\$(\w+)@',m) or re.match(r'\?(\?[0-9_A-Z])\?\$(\w+)@',m)
    return x and '/'.join(x.groups())
M=C.defaultdict(list)
for a,f in s.items():
    x=wt(f);m=re.search(r'(?m)^// Leaf:\s*(\S+)',x)
    if m and op(m[1]) and re.search(r'(?m)^\s*(namespace std \{ )?template [^<;{]*[^;{]*;',x):M[op(m[1])].append(a)
W=C.Counter();ex=C.defaultdict(list)
for f in {r[0] for r in R if r[2] in('how','check') and '/src/' in r[0]}:
    a=fa(f)
    if a in D and any(r[1]==a for r in R if r[0]==f) if False else a in D:
        o=op(D[a]['right'])
        x=rd('ready/'+f) if os.path.exists('ready/'+f) else ''
        if o and not re.search(r'(?m)^\s*(namespace std \{ )?template [^<;{]*[^;{]*;',x):W[o]+=1;ex[o].append(a)
print(sum(W.values()));print([(o,n,len(M[o])) for o,n in W.most_common(60)])
pickle.dump((dict(M),dict(ex)),open('eng/tmpl.pkl','wb'))
