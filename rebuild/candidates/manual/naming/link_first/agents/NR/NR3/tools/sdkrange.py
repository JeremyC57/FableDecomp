# every relocation-free CODAApi.lib function (>=20 bytes) looked up at each 16-byte start of the given retail ranges
import struct,sys,os,pickle
RNG=[(int(x.split('-')[0],16),int(x.split('-')[1],16)) for x in sys.argv[1:]]; sys.argv=sys.argv[:1]
exec(open('idx.py').read().split("I=pickle")[0])
T=pickle.load(open('trk.pkl','rb'))
L=open(os.environ['S']+'/sdk/gamecoda/tree/CODA/lib/Win32/CODAApi.lib','rb').read(); F={}
o=8
while o<len(L):
    n=int(L[o+48:o+58]); b=L[o+60:o+60+n]; o+=60+n+(n&1)
    if len(b)<20 or b[:2]!=b'\x4c\x01': continue
    sp,nsy=struct.unpack_from('<II',b,8); st=b[sp+18*nsy:]; i=0
    while i<nsy:
        r=b[sp+18*i:sp+18*i+18]; val,sec,typ=struct.unpack_from('<IhH',r,8)
        if sec>0 and typ==0x20:
            name=(r[:8].rstrip(b'\0') if r[:4]!=b'\0\0\0\0' else st[struct.unpack_from('<I',r,4)[0]:].split(b'\0')[0]).decode('latin1')
            h=b[20+40*(sec-1):20+40*sec]; sz,ptr,rp=struct.unpack_from('<III',h,16); nr=struct.unpack_from('<H',h,32)[0]
            c=bytearray(b[ptr+val:ptr+sz]); m=bytearray(b'\1'*len(c))
            for k in range(nr):
                v=struct.unpack_from('<I',b,rp+10*k)[0]-val
                if 0<=v<len(c):
                    for q in range(v,min(v+4,len(c))): m[q]=0
            if len(c)>=20: F.setdefault((bytes(x if y else 0 for x,y in zip(c,m)),bytes(m)),set()).add(name)
        i+=1+r[17]
for lo,hi in RNG:
    for a in range(lo,hi,16):
        for (c,m),nm in F.items():
            t=R.text[a-R.tlo:a-R.tlo+len(c)]
            if len(t)==len(c) and all(x==y or not k for x,y,k in zip(t,c,m)):
                v=T.get('%08x'%a); print('%08x'%a,len(c),sorted(nm)[:4],'| self',v[:2] if v else None)
