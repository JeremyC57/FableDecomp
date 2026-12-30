"""cmpo.py A.obj B.obj: functions whose bytes or call targets differ between two objects (addresses blanked), and those that only one has"""
import sys,struct
def fns(p):
    b=open(p,'rb').read(); m,n,_,sp,ns,oh,_=struct.unpack_from('<HHIIIHH',b,0); st=sp+18*ns; Y={}; i=0
    import re; h=lambda x:re.sub(r'\?A0x[0-9a-f]+','?A0x',x)
    while i<ns:
        x=b[sp+18*i:sp+18*i+18]; nm=(b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0')[0] if x[:4]==b'\0'*4 else x[:8].rstrip(b'\0')).decode('latin1'); v,s,t,c,a=struct.unpack_from('<IhHBB',x,8); Y[i]=(h(nm),v,s,t,c); i+=1+a
    o={}
    for i,(nm,v,s,t,c) in Y.items():
        if s>0 and t==0x20 and c in(2,3):
            sz,ro,rp,_,nr=struct.unpack_from('<IIIIH',b,20+oh+40*(s-1)+16); d=bytearray(b[ro+v:ro+sz]); R=[]
            for k in range(nr):
                q,y,_=struct.unpack_from('<IIH',b,rp+10*k)
                if q>=v: d[q-v:q-v+4]=b'\0'*4; z=Y[y][0]; R.append((q-v,'$' if z[0]=='$' or z.startswith('.') else z))
            o[nm]=(bytes(d),tuple(R))
    return o
a,b=fns(sys.argv[1]),fns(sys.argv[2])
for k in sorted(set(a)|set(b)):
    if k not in b: print('  gone',k[:150])
    elif k not in a: print('  new ',k[:150])
    elif a[k]!=b[k]: print('  differs',len(a[k][0]),'->',len(b[k][0]),k[:150])
print('compared',len(a),len(b))
