from pick import *
R=pickle.load(open(BD+'ex.pkl','rb'));H=how();n=0;S=collections.defaultdict(set)
for f,L in H.items():
    if '/src/' not in f:continue
    for A,st,w in L:
        m=re.search(r'((?:engine|stlport|libpk)/\w+\.h) with (FABLE_\w+(?:, FABLE_\w+)*).*?;\s*(\w+)\s*->\s*([\w:<>* ]+)',w)
        if m:S[m[1],m[3],m[4]].add(Q.fa(f))
for k,v in sorted(S.items(),key=lambda z:-len(z[1]))[:25]:print(len(v),k,sorted(v)[:6])
x=current(SXF['008b9970'])[0];print(x[:200]);b=x.split('\n')
for i,l in enumerate(b):
    if 'IntelligentPointer' in l:print(i+1,l[:200])
for l in H[SXF['008b9970']]:print(l)
