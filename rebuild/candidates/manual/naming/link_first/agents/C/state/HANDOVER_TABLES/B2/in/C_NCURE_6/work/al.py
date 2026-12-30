"""al.py [ROWS]: section alignment of every row's own function: HEAD's object h/ and the kit's DIR against the address (mod 16) and the four bytes before it in Fable.exe"""
import re,sys,struct
S='SCRATCH/';L=S+'lanes/CB3/';I=L+'in/C_NCURE_6/';sys.path[:0]=[S+'lanes/CD2/x5'];import fn
z=lambda s:re.sub('A0x[0-9a-f]{8}','A0x',s);M=re.compile(r'^\s*#\s*pragma\s+optimize\s*\([^)]*\)',re.M)
def al(o,n):
    b=open(o,'rb').read();ns,=struct.unpack_from('<H',b,2);sp,k=struct.unpack_from('<II',b,8);st=sp+18*k;i=0
    while i<k:
        x=b[sp+18*i:sp+18*i+18];m=(b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0')[0] if x[:4]==b'\0'*4 else x[:8].rstrip(b'\0')).decode('latin1');s,=struct.unpack_from('<h',x,12)
        if s>0 and z(m)==z(n):f,=struct.unpack_from('<I',b,20+40*(s-1)+36);return 1<<(((f>>20)&15)-1)
        i+=1+x[17]
D=sys.argv[1] if len(sys.argv)>1 else L+'nv/vtp/C_NCURE_6/n';H=L+'nv/vtp/C_NCURE_6/h';bad=0
for r in open(I+'rows.txt').read().split():
    t=open(I+'src/%s.cpp'%r,errors='replace').read();n=re.search(r'^// Leaf:\s*(\S+)',t,re.M)[1];k=al('%s/%s.obj'%(D,r),n)
    ho=None
    for x in(n,):ho=al('%s/%s.obj'%(H,r),x)
    v=int(r,16);p=fn.rd(v-4,4).hex();ok=k and v%k==0;w='same' if ho==k else 'CHANGED %s->%s'%(ho,k)
    if k==1 and v%16==0 and p.endswith('cc'):ok=False
    if not ok:bad+=1
    print(r,ho,k,v%16,p,w,'' if ok else 'LOOK')
print('ALIGN rows to look at',bad)
