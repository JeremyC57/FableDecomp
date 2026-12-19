import sys,re
L=open(sys.argv[1]).read().split('\n'); base=int(sys.argv[2],16)
r=[];b=[]
for l in L[3:]:
    if l.startswith(('---','+++','@@')): continue
    if l[:1] in '- ': r.append(l[1:])
    if l[:1] in '+ ': b.append(l[1:])
n=min(len(r),len(b))
for i in range(n):
    m1=re.match(r'(j\w+) 0x([0-9a-f]+)',r[i]); m2=re.match(r'(j\w+) 0x([0-9a-f]+)',b[i])
    if m1 and m2:
        t1=int(m1.group(2),16)-base; t2=int(m2.group(2),16)
        if t1!=t2: print(i,r[i],'->',hex(t1),'| built',hex(t2))
