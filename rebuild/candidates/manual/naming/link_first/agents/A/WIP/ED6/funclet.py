"""funclet.py OBJ:ADDR .. : the .text$x sections (unwind code and __ehhandler thunks) of OBJ against Fable.exe from ADDR on; each relocation with its name and the address Fable.exe has there"""
import sys,os,struct
e=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',e,0x3c)[0]; ns,=struct.unpack_from('<H',e,pe+6); oh,=struct.unpack_from('<H',e,pe+20)
def rd(va,n):
    r=va-0x400000
    for i in range(ns):
        vs,v,rs,ra=struct.unpack_from('<IIII',e,pe+24+oh+40*i+8)
        if v<=r<v+max(vs,rs): return e[ra+r-v:ra+r-v+n]
for q in sys.argv[1:]:
    p,a=q.rsplit(':',1); a=int(a,16); b=open(p,'rb').read(); n,=struct.unpack_from('<H',b,2); sp,nn=struct.unpack_from('<II',b,8); st=sp+18*nn
    def nm(i):
        o=sp+18*i; return b[o:o+8].rstrip(b'\0').decode('latin1') if b[o:o+4]!=b'\0'*4 else b[st+struct.unpack_from('<I',b,o+4)[0]:].split(b'\0',1)[0].decode('latin1')
    for k in range(n):
        h=20+40*k
        if b[h:h+8].rstrip(b'\0')!=b'.text$x': continue
        z,r,rr=struct.unpack_from('<III',b,h+16); nr,=struct.unpack_from('<H',b,h+32); x=bytearray(b[r:r+z]); y=bytearray(rd(a,z)); R=[]
        for j in range(nr):
            o,i,t=struct.unpack_from('<IIH',b,rr+10*j); v,=struct.unpack_from('<I',y,o); R.append('%x %s -> %08x'%(o,nm(i),(a+o+4+v)&0xffffffff if t==0x14 else v)); x[o:o+4]=y[o:o+4]=b'\0'*4
        print(os.path.basename(p),'%08x'%a,z,'bytes','EQUAL' if x==y else 'DIFFERS','; '.join(R))
