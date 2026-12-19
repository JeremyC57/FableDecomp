import sys,re,difflib
def rd(f):
    L=open(f).read().split('\n'); r=[];b=[]
    for l in L[3:]:
        if l.startswith(('---','+++','@@')): continue
        if l.startswith('-'): r.append(l[1:])
        elif l.startswith('+'): b.append(l[1:])
        elif l.startswith(' '): r.append(l[1:]); b.append(l[1:])
    return r,b
def n(x):
    x=re.sub(r'^(call|j[a-z]+) 0x[0-9a-f]+',r'\1 X',x); x=re.sub(r'esp \+ 0x[0-9a-f]+','esp+S',x)
    x=re.sub(r'0x[0-9a-f]{6,}','X',x); x=re.sub(r'\[0\]','[X]',x); x=re.sub(r'(, |push )0$',r'\1X',x); return x
r,b=rd(sys.argv[1])
sm=difflib.SequenceMatcher(None,[n(x) for x in r],[n(x) for x in b],autojunk=False)
for t,i1,i2,j1,j2 in sm.get_opcodes():
    if t!='equal':
        print(t,i1,j1); [print('  R',x) for x in r[i1:i2]]; [print('  B',x) for x in b[j1:j2]]
