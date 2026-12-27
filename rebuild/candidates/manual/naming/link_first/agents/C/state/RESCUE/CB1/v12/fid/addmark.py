import sys,re
M=b'// Fidelity: scaffolding, not retail'
for f in sys.argv[1:]:
    b=open(f,'rb').read().split(b'\n'); n=0
    for i,l in enumerate(b):
        s=l.rstrip(b'\r')
        if re.match(rb'namespace *\{',s) and b'Fidelity' not in s and not(i and b'Fidelity' in b[i-1]):
            cr=l[len(s):]; m=re.match(rb'(namespace *\{)\s*(?://\s*(.*))?$',s); assert m,(f,s)
            t=m[2]; b[i]=m[1]+b'   '+M+((b': '+re.sub(rb'^no retail function:?\s*',b'',t)) if t and re.sub(rb'^no retail function:?\s*',b'',t) else b'')+cr; n+=1
    if n: open(f,'wb').write(b'\n'.join(b)); print(f.split('/')[-1],n)
