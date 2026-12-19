import sys,re,collections
L=open(sys.argv[1]).read().split('\n'); r=[];b=[]
for l in L[3:]:
    if l.startswith(('---','+++','@@')): continue
    if l.startswith('-'): r.append(l[1:])
    elif l.startswith('+'): b.append(l[1:])
    elif l.startswith(' '): r.append(l[1:]); b.append(l[1:])
def sk(x): return re.sub(r'esp \+ 0x[0-9a-f]+','esp+S',re.sub(r'0x[0-9a-f]{3,}|\b0\b','X',x))
import difflib
sm=difflib.SequenceMatcher(None,[sk(x) for x in r],[sk(x) for x in b],autojunk=False)
m=collections.Counter()
for t,i1,i2,j1,j2 in sm.get_opcodes():
    if t in('equal','replace') and i2-i1==j2-j1:
        for i,j in zip(range(i1,i2),range(j1,j2)):
            a=re.findall(r'esp \+ (0x[0-9a-f]+)',r[i]); c=re.findall(r'esp \+ (0x[0-9a-f]+)',b[j])
            if a and c and sk(r[i])==sk(b[j]): m[(int(a[0],16),int(c[0],16))]+=1
# note: push depth not normalized; print raw pairs with delta
for (a,c),n in sorted(m.items()):
    if a!=c: print(hex(a),'->',hex(c),n)
