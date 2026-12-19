import sys,re,difflib
# skel.py q2out : mnemonic-only diff from the q2 unified diff body (rebuild both sides)
L=open(sys.argv[1]).read().split('\n')
r=[];b=[]
for l in L[3:]:
    if l.startswith('@@') or not l: continue
    t=l[1:].split(' ')[0]
    if l[0]=='-': r.append(t)
    elif l[0]=='+': b.append(t)
    elif l[0]==' ': r.append(t); b.append(t)
sm=difflib.SequenceMatcher(None,r,b,autojunk=False)
n=sum(max(i2-i1,j2-j1) for op,i1,i2,j1,j2 in sm.get_opcodes() if op!='equal')
print('skel_diff',n,'r',len(r),'b',len(b))
if len(sys.argv)>2:
    for op,i1,i2,j1,j2 in sm.get_opcodes():
        if op!='equal': print(op,i1,r[i1:i2],b[j1:j2])
