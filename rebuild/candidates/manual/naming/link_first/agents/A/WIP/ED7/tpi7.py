"""tpi7.py PDB INDEX(hex).. : member function and procedure type records by type index (return, class, calling convention, argument types)"""
import sys,struct,os
S=os.environ['S']; b=open(S+'/pdb/debug tlc/'+sys.argv[1],'rb').read(); ps,_,np,ds,_,rt=struct.unpack_from('<6I',b,32); pg=lambda i:b[i*ps:i*ps+ps]; n=lambda z:(z+ps-1)//ps
m=struct.unpack_from('<%dI'%n(n(ds)*4),b,52); d=b''.join(pg(i) for i in struct.unpack('<%dI'%n(ds),b''.join(pg(i) for i in m)[:4*n(ds)]))
k=struct.unpack_from('<I',d)[0]; z=struct.unpack_from('<%dI'%k,d,4); o=4+4*k
for i in range(3):
    c=n(z[i]) if z[i]!=0xffffffff else 0
    if i==2: T=b''.join(pg(x) for x in struct.unpack_from('<%dI'%c,d,o))[:z[2]]
    o+=4*c
v,h,lo,hi,_=struct.unpack_from('<5I',T); q=h; X={}; w={int(x,16) for x in sys.argv[2:]}; R=[]
for t in range(lo,hi): l=struct.unpack_from('<H',T,q)[0]; R.append((q,l)); q+=2+l
rec=lambda t:T[R[t-lo][0]+2:R[t-lo][0]+2+R[t-lo][1]]
N={3:'void',0x75:'unsigned int',0x22:'unsigned long',0x74:'int',0x12:'long',0x30:'bool',0x40:'float'}
for t in w:
    r=rec(t); k=struct.unpack_from('<H',r)[0]
    if k==0x1009: rv,cl,th,cc,at,na,al,adj=struct.unpack_from('<IIIBBHIi',r,2); a=rec(al); c=struct.unpack_from('<I',a,2)[0]; print(hex(t),'returns',N.get(rv,hex(rv)),'convention',cc,'args',[N.get(x,hex(x)) for x in struct.unpack_from('<%dI'%c,a,6)])
    else: print(hex(t),hex(k),r[:40])
