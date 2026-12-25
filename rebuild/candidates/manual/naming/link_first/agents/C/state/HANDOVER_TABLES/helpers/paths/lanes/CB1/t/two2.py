# two2.py DIR ROW...: HEAD text against DIR/ROW.cpp: symbols gone/new, defined functions with other bytes or relocations; pk_all; vtgate2
import sys,os; sys.path.insert(0,os.environ['L']+'/t')
from lib import *
def coff(p):
    d=open(p,'rb').read(); sp,n=struct.unpack_from('<II',d,8); st=sp+18*n; i=0; S={}
    while i<n:
        r=d[sp+18*i:sp+18*i+18]; nm=(d[st+struct.unpack_from('<I',r,4)[0]:].split(b'\0',1)[0] if r[:4]==b'\0'*4 else r[:8].rstrip(b'\0')).decode('latin1'); v,sec,t,c,x=struct.unpack_from('<IhHBB',r,8); S[i]=(nm,v,sec,c); i+=1+x
    F={}
    for nm,v,sec,c in S.values():
        if sec>0 and nm[:1] in '?_@' and c in(2,3) and not nm.startswith('$'):
            q=struct.unpack_from('<8sIIIIIIHHI',d,20+40*(sec-1)); b=bytearray(d[q[4]:q[4]+q[3]]) if q[4] else b''; R=[]
            for k in range(q[7]):
                a,si,t=struct.unpack_from('<IIH',d,q[5]+10*k); R.append((a,re.sub('A0x[0-9a-f]{8}','A0x',S[si][0])))
            F[re.sub('A0x[0-9a-f]{8}','A0x',nm)]=(bytes(b),R)
    return F,{re.sub('A0x[0-9a-f]{8}','A0x',x[0]) for x in S.values() if x[0][:1] in '?_@'}
D=sys.argv[1]
for a in sys.argv[2:]:
    h=D+'/h_%s.obj'%a; n=D+'/%s.obj'%a; t=os.path.dirname(src(a))+'/_h_%s.cpp'%a; open(W+'/'+t,'w').write(head(src(a)))
    try: cc(t,h,flags(a))
    finally: os.unlink(W+'/'+t)
    r=cc(os.path.relpath(D+'/%s.cpp'%a,W),n,flags(a)); 
    if r[0]: print(a,r); continue
    A,sa=coff(h);B,sb=coff(n); print('==',a,'gone',sorted(sa-sb),'\n   new',sorted(sb-sa),'\n   differs',[x for x in A if x in B and A[x]!=B[x]])
    r=subprocess.run(['python3','-I','-B',LT+'/pk_all/pk_all.py',n,a,'--leaf=x','--tsv','--nohome=rebuild/oracles/nohome_copies.tsv','--reach-vtables'],capture_output=True,text=True,cwd=W); print(r.stdout[:1500])
    r=subprocess.run(['python3',LT+'/coordinator/vtgate2.py',n],capture_output=True,text=True,cwd=W); print(r.stdout[:1500])
