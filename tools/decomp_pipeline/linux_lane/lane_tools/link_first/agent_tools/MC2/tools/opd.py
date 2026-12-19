import sys,difflib
# opd.py q2out : mnemonic-aligned diff blocks (retail R vs built B)
L=open(sys.argv[1]).read().split('\n')
r=[];b=[]
for l in L[3:]:
    if l.startswith(('---','+++','@@')): continue
    if l.startswith('-'): r.append(l[1:])
    elif l.startswith('+'): b.append(l[1:])
    elif l.startswith(' '): r.append(l[1:]); b.append(l[1:])
m=lambda x:x.split(' ')[0]
sm=difflib.SequenceMatcher(None,[m(x) for x in r],[m(x) for x in b],autojunk=False)
for op,a1,a2,b1,b2 in sm.get_opcodes():
    if op!='equal': print(op,a1,'R:',' | '.join(r[a1:a2])[:400]); print('   ',b1,'B:',' | '.join(b[b1:b2])[:400])
