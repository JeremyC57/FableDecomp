def sub(f,*prs):
    t=open(f).read()
    for a,b in prs:
        assert t.count(a)==1,(f,a[:60],t.count(a));t=t.replace(a,b)
    open(f,'w').write(t)
sub('cover.py',("    for a,d in D.items():      ","""    FLT={}
    if os.path.exists(ORD+'tc/FAULTS.tsv'):
        for l in open(ORD+'tc/FAULTS.tsv',errors='surrogateescape').read().split('\\n')[1:]:
            q=l.split('\\t')
            if len(q)>5 and q[1] in SXF and SXF[q[1]] not in FLT:FLT[SXF[q[1]]]=q[0]+': '+q[5][:200]
    for f,w in FLT.items():H[f].append(('-','fault',w))
    for a,d in D.items():      """))
t=open('mkauto.py').read()
t=t.replace("l[1]!='applied'","l[1] not in('applied','fault')");open('mkauto.py','w').write(t)
sub('conf.py',("q[2]=='applied'","q[2] in('applied','fault')"))
import ast
for f in('cover.py','mkauto.py','conf.py'):ast.parse(open(f).read())
