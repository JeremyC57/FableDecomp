# ucb.py KDIR.. : every differing copy of neq.txt against the row's HEAD object, bytes with relocations masked and relocation targets (idea: SR28's uc.py). STOP = called and new or changed
import sys,re
exec(open('LANEROOT/p9_b7/tools/objdiff.py').read().split('(a,ua)')[0])
B='LANEROOT/p9_b7/'
def F(p):
    try: f=rd(p)[0]
    except Exception: return {}
    o={}
    for s,(sel,b,r) in f.items():
        b=bytearray(b)
        for x in r: b[x[0]:x[0]+4]=b'\0'*4
        o[re.sub(r'\?A0x\w{8}','?A0x',s)]=(bytes(b),[x[1] for x in r])
    return o
for k in sys.argv[1:]:
    st=lk=sm=0; C={}
    for l in open(B+k+'/neq.txt'):
        q=l.split()
        if len(q)<9 or q[1]!='home': continue
        a=q[0]; s=re.sub(r'\?A0x\w{8}','?A0x',q[-1])
        if a not in C: C[a]=(F(B+k+'/hh/%s.obj'%a),F(B+k+'/no/%s.obj'%a))
        h,n=C[a][0].get(s),C[a][1].get(s)
        if n is None: print(k,a,'?',s[:100]); continue
        if h and h[0]==n[0]: sm+=1; continue
        u=q[6]=='reach=y'; st+=u; lk+=not u
        print('STOP' if u else 'LOOK',k,a,q[2],'HEAD',len(h[0]) if h else 'none','now',len(n[0]),s[:110])
    print('== ucb',k,'STOP',st,'LOOK',lk,'as at HEAD',sm)
