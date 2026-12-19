import sys
L=open(sys.argv[1]).read().split('\n'); a,z=int(sys.argv[2]),int(sys.argv[3])
r=[];b=[]
for l in L[3:]:
    if l.startswith(('---','+++','@@')): continue
    if l.startswith('-'): r.append(l[1:])
    elif l.startswith('+'): b.append(l[1:])
    elif l.startswith(' '): r.append(l[1:]); b.append(l[1:])
for i in range(a,z):
    x=r[i] if i<len(r) else ''; y=b[i] if i<len(b) else ''
    print('%4d %-45s %s %s'%(i,x[:45],'  ' if x==y else '<>',y[:50]))
