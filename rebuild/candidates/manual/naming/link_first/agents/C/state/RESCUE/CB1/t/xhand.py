"""xhand.py OBJOLD OBJNEW HAND LST [write]: callee pairs that stand only in EH funclets (.text$x) of the row's own function; prints missing HAND lines"""
import sys,struct,os
def load(p):
    b=open(p,'rb').read(); ns,_,so,n=struct.unpack_from('<HIII',b,2); st=so+n*18
    nm=lambda r:(b[st+struct.unpack_from('<I',r,4)[0]:].split(b'\0',1)[0] if r[:4]==b'\0\0\0\0' else r[:8].rstrip(b'\0')).decode('latin1')
    sy={}; i=0; own={}
    while i<n:
        r=b[so+i*18:so+i*18+18]; sy[i]=(nm(r),struct.unpack_from('<h',r,12)[0]); i+=1+r[17]
    S=[]
    for k in range(ns):
        h=b[20+k*40:60+k*40]; na=h[:8].rstrip(b'\0').decode(); pr,_,nr=struct.unpack_from('<IIH',h,24)[0],0,struct.unpack_from('<H',h,32)[0]
        S.append((na,[sy.get(struct.unpack_from('<IIH',b,pr+j*10)[1],('?',0)) for j in range(nr)]))
    return sy,S
O,N,H,LST=sys.argv[1:5]
Q=[l.rstrip('\n').split('\t') for l in open(H)]; have={(q[0],q[1]) for q in Q}; new={q[0]:(q[1],q[2]) for q in Q if len(q)>3 and q[0]==q[3]}
add=[]
for a in open(LST).read().split():
    if a not in new: continue
    try: so,o=load(f'{O}/{a}.obj'); sn,n=load(f'{N}/{a}.obj')
    except FileNotFoundError as e: print(a,'no object',e); continue
    def f(sy,S,own):
        r=[]
        for na,rel in S:
            if na!='.text$x': continue
            r.append([x[0] for x in rel])
        return r
    # funclets of the own function: the scope labels name it
    def fun(sy,S,own):
        sec={s for nm,s in sy.values() if s>0 and nm.startswith('__ehhandler$'+own)}
        return [ [x[0] for x in S[s-1][1]] for s in sorted(sec)]
    A,B=fun(so,o,new[a][0]),fun(sn,n,new[a][1])
    if [len(x) for x in A]!=[len(x) for x in B]:
        if A or B: print(a,'funclet relocs differ',[len(x) for x in A],[len(x) for x in B],B)
        continue
    for x,y in zip(A,B):
        for p,q in zip(x,y):
            if p!=q and not p.startswith(('__ehhandler','$','__ehfuncinfo')) and (a,p) not in have: have.add((a,p)); add.append((a,p,q)); print(a,p,q)
if len(sys.argv)>5: open(H,'a').write(''.join('%s\t%s\t%s\t-\n'%x for x in add))
