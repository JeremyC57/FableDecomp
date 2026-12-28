"""bcmp.py OBJ 'regex=addr' .. : the bytes of an object's functions against Fable.exe, relocation words masked. Prints size, number of differing bytes and the first places."""
import struct,sys,re,os
exe=os.environ.get('FABLE_EXE') or '/tmp/claude-0/s/912842151751/scratchpad/dl/game/Fable The Lost Chapters/Fable.exe'
X=open(exe,'rb').read(); pe=struct.unpack_from('<I',X,0x3c)[0]; n=struct.unpack_from('<H',X,pe+6)[0]; o=pe+24+struct.unpack_from('<H',X,pe+20)[0]
SE=[struct.unpack_from('<IIII',X,o+40*i+8) for i in range(n)]
def at(va,k):
    r=va-0x400000
    for vs,v,rs,p in SE:
        if v<=r<v+max(vs,rs): return X[p+r-v:p+r-v+k]
d=open(sys.argv[1],'rb').read(); _,_,sy,ns=struct.unpack_from('<HIII',d,2); st=sy+18*ns; oh=struct.unpack_from('<H',d,16)[0]; F={}; i=0
while i<ns:
    x=d[sy+18*i:sy+18*i+18]; nm=(d[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0',1)[0] if x[:4]==b'\0\0\0\0' else x[:8].rstrip(b'\0')).decode('latin1'); v,s,ty,cl,ax=struct.unpack_from('<IhHBB',x,8)
    if ty==0x20 and s>0: F[nm]=(s,v)
    i+=1+ax
for a in sys.argv[2:]:
    rx,_,ad=a.rpartition('='); H=[k for k in F if re.search(rx,k)]
    if len(H)!=1: print(ad,'functions that fit:',H[:4]); continue
    s,v=F[H[0]]; h=20+oh+40*(s-1); sz,po,ro=struct.unpack_from('<III',d,h+16); nr=struct.unpack_from('<H',d,h+32)[0]; b=bytearray(d[po+v:po+sz]); e=bytearray(at(int(ad,16),len(b)))
    for j in range(nr):
        p=struct.unpack_from('<I',d,ro+10*j)[0]-v; b[p:p+4]=e[p:p+4]=b'\0\0\0\0'
    D=[k for k in range(len(b)) if b[k]!=e[k]]; print(ad,'bytes',len(b),'relocations',nr,'differing',len(D),['%x'%k for k in D[:12]],H[0][:60])
