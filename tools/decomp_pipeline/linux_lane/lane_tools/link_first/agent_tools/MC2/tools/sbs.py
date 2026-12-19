import sys
L=open(sys.argv[1]).read().split('\n')
r=[];b=[]
for l in L[3:]:
    if l.startswith(('---','+++','@@')): continue
    if l[:1] in '- ': r.append(l[1:])
    if l[:1] in '+ ': b.append(l[1:])
a,z=int(sys.argv[2]),int(sys.argv[3])
for i in range(a,z): print(f"{i:5} {r[i] if i<len(r) else '':45.45} | {b[i] if i<len(b) else ''}")
