import sys,re
L=open(sys.argv[1]).read().split('\n')
r=[];b=[]
for l in L[3:]:
    if l.startswith(('---','+++','@@')): continue
    if l.startswith('-'): r.append(l[1:])
    elif l.startswith('+'): b.append(l[1:])
    elif l.startswith(' '): r.append(l[1:]); b.append(l[1:])
n=lambda x: re.sub(r'0x[0-9a-f]{3,}','X',x)
import difflib
sm=difflib.SequenceMatcher(None,[n(x) for x in r],[n(x) for x in b],autojunk=False)
print('fulldiff',sum(max(a2-a1,b2-b1) for op,a1,a2,b1,b2 in sm.get_opcodes() if op!='equal'))
