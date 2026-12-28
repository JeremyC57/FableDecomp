"""scopes.py PDB OBJ-END NAME : the parameters, the locals and the block scopes of one function, in the order of the PDB (types by index, names for pointers/classes)"""
import sys,struct,importlib.util
p='/tmp/claude-0/s/912842151751/scratchpad/wt_coord/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/srclines.py'
src=open(p).read().split("\nif __name__")[0]; src=src[:src.index('\ndef main')] if '\ndef main' in src else src
G={'__name__':'x'}; exec(compile(src[:src.index('\nif ')] if False else src.split('\np = Pdb(')[0],p,'exec'),G) if '\np = Pdb(' in src else exec(compile(src,p,'exec'),G)
P=G['Pdb'](sys.argv[1]); M=P.modules(); t=P.stream(2); h=struct.unpack_from('<IIIII',t); lo,hi=h[2],h[3]; o=h[1]; T={}
for i in range(lo,hi): n,=struct.unpack_from('<H',t,o); T[i]=t[o+2:o+2+n]; o+=2+n
B={0x40:'float',0x41:'double',0x12:'long',0x22:'ulong',0x74:'int',0x75:'uint',0x30:'bool',0x20:'uchar',0x10:'char',3:'void',0x11:'short',0x21:'ushort'}
def nm(i,d=0):
    if i<lo: b=B.get(i&0xff,hex(i)); return b+('*' if i&0xf00 else '')
    r=T.get(i)
    if not r or d>5: return hex(i)
    k,=struct.unpack_from('<H',r)
    if k==0x1002: u,a=struct.unpack_from('<II',r,2); return nm(u,d+1)+(' const' if a&0x400 else '')+('&' if (a>>5)&7==1 else '*')
    if k==0x1001: u,m=struct.unpack_from('<IH',r,2); return ('const ' if m&1 else '')+nm(u,d+1)
    if k in(0x1504,0x1505):
        q=20; v,=struct.unpack_from('<H',r,q-0); q=2+2+2+4+4+4; v,=struct.unpack_from('<H',r,q); q+=2 if v<0x8000 else {0x8000:3,0x8001:4,0x8002:4,0x8003:6,0x8004:6}.get(v,2); return r[q:].split(b'\0')[0].decode('latin1')
    if k==0x1507: return r[14:].split(b'\0')[0].decode('latin1')
    if k==0x1503: e,ix=struct.unpack_from('<II',r,2); v,=struct.unpack_from('<H',r,10); return nm(e,d+1)+'[%d bytes]'%v
    return 'type%x'%k
for m,x in M.items():
    if not m.endswith(sys.argv[2].lower()) or x[0]==0xffff: continue
    s=P.stream(x[0])[:x[1]]; i=4; on=0; dep=0
    while i+4<=len(s):
        n,k=struct.unpack_from('<HH',s,i); r=s[i+4:i+2+n]; z=lambda q: r[q:].split(b'\0')[0].decode('latin1')
        if k in(0x110f,0x1110) and z(35)==sys.argv[3]: on=1; dep=0; print(m,z(35),'size',struct.unpack_from('<I',r,12)[0])
        elif on:
            if k==0x1103: ln,of=struct.unpack_from('<II',r,8); print('  '*(dep+1)+'{ +%x len %x'%(of,ln)); dep+=1
            elif k==6:
                if dep==0: on=0; break
                dep-=1; print('  '*(dep+1)+'}')
            elif k==0x110b: of,ty=struct.unpack_from('<iI',r); print('  '*(dep+1)+'%s %s  [ebp%+#x]'%(nm(ty),z(8),of))
            elif k==0x1111: of,ty,rg=struct.unpack_from('<iIH',r); print('  '*(dep+1)+'%s %s  [r%d%+#x]'%(nm(ty),z(10),rg,of))
            elif k==0x1106: ty,rg=struct.unpack_from('<IH',r); print('  '*(dep+1)+'%s %s  reg%d'%(nm(ty),z(6),rg))
            elif k==0x110c or k==0x110d: ty,of,sg=struct.unpack_from('<IIH',r); print('  '*(dep+1)+'static %s %s'%(nm(ty),z(10)))
            elif k!=0x1012: print('  '*(dep+1)+'rec %x'%k)
        i+=2+n
