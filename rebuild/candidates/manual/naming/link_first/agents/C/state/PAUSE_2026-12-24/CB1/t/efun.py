# efun.py ROW...: every _$E function of the object of ROW, disassembled refs (symbol, addend) and bytes with relocs masked; needs L/obj/vs objects
import sys,os,struct
for a in sys.argv[1:]:
    p=a if a.endswith('.obj') else os.environ['L']+'/obj/vs/%s.obj'%a
    d=open(p,'rb').read(); ns=struct.unpack_from('<H',d,2)[0]; sp,n=struct.unpack_from('<II',d,8); st=sp+18*n; i=0; S={}
    while i<n:
        r=d[sp+18*i:sp+18*i+18]; nm=(d[st+struct.unpack_from('<I',r,4)[0]:].split(b'\0',1)[0] if r[:4]==b'\0'*4 else r[:8].rstrip(b'\0')).decode('latin1'); v,sec,t,c,x=struct.unpack_from('<IhHBB',r,8); S[i]=(nm,v,sec,c); i+=1+x
    for nm,v,sec,c in S.values():
        if nm.startswith('_$E') and sec>0:
            q=struct.unpack_from('<8sIIIIIIHHI',d,20+40*(sec-1)); b=d[q[4]+v:q[4]+q[3]]; R=[]
            for j in range(q[7]):
                o,si,t=struct.unpack_from('<IIH',d,q[5]+10*j); R.append(('%x'%o,S[si][0][:60]))
            print(a,nm,q[3],b.hex(),R)
