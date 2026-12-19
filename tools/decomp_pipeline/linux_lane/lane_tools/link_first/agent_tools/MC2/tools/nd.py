import re,difflib,sys
# nd.py q2out : operand-normalized diff blocks (relocs/call targets masked)
L=open(sys.argv[1]).read().split('\n')
r=[];b=[]
for l in L[3:]:
    if l.startswith(('---','+++','@@')): continue
    if l.startswith('-'): r.append(l[1:])
    elif l.startswith('+'): b.append(l[1:])
    elif l.startswith(' '): r.append(l[1:]); b.append(l[1:])
def nn(x):
    x=re.sub(r'0x[0-9a-f]{5,}','X',x); x=re.sub(r'call 0x[0-9a-f]+','call X',x); x=re.sub(r'(push|mov [^,]+,) 0$',r'\1 X',x); x=x.replace('[0]','[X]')
    if '-s' in sys.argv: x=re.sub(r'(j[a-z]+) 0x[0-9a-f]+',r'\1 J',x); x=re.sub(r'esp \+ 0x[0-9a-f]+','esp+S',x)
    return x
sm=difflib.SequenceMatcher(None,[nn(x) for x in r],[nn(x) for x in b],autojunk=False)
n=0
for op,a1,a2,b1,b2 in sm.get_opcodes():
    if op!='equal':
        n+=max(a2-a1,b2-b1)
        if '-q' not in sys.argv: print(op,a1,'R:',' | '.join(r[a1:a2])[:500]); print('   ',b1,'B:',' | '.join(b[b1:b2])[:500])
print('ndiff',n)
