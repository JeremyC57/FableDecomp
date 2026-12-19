import sys,re
def norm(x):
    x=re.sub(r'^(call|j[a-z]+) 0x[0-9a-f]+',r'\1 X',x)
    x=re.sub(r'0x[0-9a-f]{6,}','X',x); x=re.sub(r'\[0\]','[X]',x); x=re.sub(r', 0$',', X',x); x=re.sub(r'push 0$','push X',x)
    return x
for f in sys.argv[1:]:
    L=open(f).read().split('\n'); r=[];b=[]
    for l in L[3:]:
        if l.startswith(('---','+++','@@')): continue
        if l.startswith('-'): r.append(l[1:])
        elif l.startswith('+'): b.append(l[1:])
        elif l.startswith(' '): r.append(l[1:]); b.append(l[1:])
    import difflib
    sm=difflib.SequenceMatcher(None,[norm(x) for x in r],[norm(x) for x in b],autojunk=False)
    d=sum(max(i2-i1,j2-j1) for t,i1,i2,j1,j2 in sm.get_opcodes() if t!='equal')
    print(f, d)
