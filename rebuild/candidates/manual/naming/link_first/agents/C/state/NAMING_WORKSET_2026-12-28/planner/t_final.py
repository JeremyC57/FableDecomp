from conf import *
D=naming();K=C.Counter();P=C.Counter();T=C.Counter();RS=C.Counter();FF=C.defaultdict(int);ks=C.Counter()
for l in open(ORD+'HOW.tsv',errors='replace').read().split('\n')[1:]:
    if not l:continue
    f,a,s,w=l.split('\t',3);T[s]+=1
    if s!='how':continue
    k='test' if '/tests/' in f else 'header' if '/include/' in f else 'row';P[k]+=1;FF[f]+=1
    K[(D.get(a) or {}).get('kind','-')]+=1
    m=re.search(r'\[script: (.*)\]\s*$',w);r=m[1] if m else 'not tried'
    r=re.sub(r"\?.*|@\S+|_\w+|[0-9a-f]{8}.*|\d+.*",'',r).strip()[:46]
    if k=='row':RS[r]+=1
print(dict(T));print(dict(P));print(K.most_common());print(RS.most_common(22));print(len(FF),'files; per kind',C.Counter('test' if '/tests/' in f else 'header' if '/include/' in f else 'row' for f in FF))
