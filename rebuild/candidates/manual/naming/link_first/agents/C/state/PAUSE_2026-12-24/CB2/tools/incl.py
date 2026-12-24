"""incl.py HEADER(engine/X.h).. : rows of the tree W whose text includes the header, directly or through other headers / rows"""
import os,re,sys
W=os.environ['W']; I={}
for b in ('rebuild/include','rebuild/src/compiled'):
    for d,_,F in os.walk(W+'/'+b):
        for f in F:
            if f.endswith(('.h','.cpp','.inc','.hpp')):
                p=d+'/'+f; I[p]=re.findall(r'^\s*#\s*include\s*["<]([^">]+)[">]',open(p,errors='replace').read(),re.M)
B={}
for p,L in I.items():
    for i in L:
        q=[os.path.normpath(x) for x in (W+'/rebuild/include/'+i,os.path.dirname(p)+'/'+i)]
        for x in q:
            if x in I: B.setdefault(x,set()).add(p); break
S=[W+'/rebuild/include/'+h for h in sys.argv[1:]]; seen=set(S)
while S:
    for y in B.get(S.pop(),()):
        if y not in seen: seen.add(y); S.append(y)
print('\n'.join(sorted({re.search(r'_([0-9a-f]{8})\.cpp$',x)[1] for x in seen if re.search(r'_[0-9a-f]{8}\.cpp$',x)})))
