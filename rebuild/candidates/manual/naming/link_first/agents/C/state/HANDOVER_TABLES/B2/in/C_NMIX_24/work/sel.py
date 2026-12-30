"""sel.py: selection of each row's own function in HEAD's object and in the kit's object: 0 = strong, 2 = pick-any, ..."""
import struct,re
B='SCRATCH/lanes/CD2/x24/'
h=lambda x:re.sub(r'\?A0x[0-9a-f]*@','?A0x@',x)
def sel(p,want):
    b=open(p,'rb').read(); m,n,_,sp,ns,oh,_=struct.unpack_from('<HHIIIHH',b,0); st=sp+18*ns; i=0; S={}; o=None
    while i<ns:
        x=b[sp+18*i:sp+18*i+18]; nm=(b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0')[0] if x[:4]==b'\0'*4 else x[:8].rstrip(b'\0')).decode('latin1'); v,s,t,c,a=struct.unpack_from('<IhHBB',x,8)
        if c==3 and a and s>0 and v==0 and nm[:1]=='.': S[s]=b[sp+18*(i+1)+14]
        if c==2 and s>0 and t==0x20 and h(nm)==h(want): o=(nm,s)
        i+=1+a
    if not o: return None
    ch=struct.unpack_from('<I',b,20+oh+40*(o[1]-1)+36)[0]; return S.get(o[1]) if ch&0x1000 else 0
for l in open(B+'j/meas.tsv'):
    r,a,b,x,y=l.rstrip('\n').split('\t')
    s,t=sel(a,x),sel(b,y)
    if s!=t: print(r,s,'->',t,y[:120])
print('SELDONE')
