"""pdblocals.py OBJ_PART NAME_PART [PDB] : the frame variables (S_BPREL32, S_REGREL32, S_REGISTER) of the functions of one object in FableWin.pdb, with the class name of their type"""
import sys,os,struct; sys.path.insert(0,os.environ['S']+'/keep/oc_tools'); from srclines import Pdb
p=Pdb(sys.argv[3] if len(sys.argv)>3 else '/tmp/claude-0/s/849410746575/scratchpad/pdb/debug tlc/FableWin.pdb'); M=p.modules()
t=p.stream(2); ver,hs,lo,hi,nb=struct.unpack_from('<5I',t,0); off={}; o=hs; i=lo
while i<hi: off[i]=o; o+=2+struct.unpack_from('<H',t,o)[0]; i+=1
def num(o):
    v,=struct.unpack_from('<H',t,o); return (v,o+2) if v<0x8000 else (struct.unpack_from({0x8000:'<b',0x8001:'<h',0x8002:'<H',0x8003:'<i',0x8004:'<I'}[v],t,o+2)[0],o+2+{0x8000:1,0x8001:2,0x8002:2,0x8003:4,0x8004:4}[v])
def ty(i,d=0):
    if i<0x1000: return {0x12:'long',0x22:'unsigned long',0x74:'int',0x75:'unsigned',0x30:'bool',0x40:'float',0x3:'void',0x403:'void*'}.get(i,hex(i))
    if i not in off or d>4: return '?%x'%i
    o=off[i]; n,l=struct.unpack_from('<HH',t,o); z=lambda a:t[a:t.index(b'\0',a)].decode('latin1')
    if l in(0x1504,0x1505): _,e=num(o+20); return z(e)
    if l==0x1002: u,a=struct.unpack_from('<II',t,o+4); return ty(u,d+1)+('&' if (a>>5)&7==1 else '*')
    if l==0x1001: return 'const '+ty(struct.unpack_from('<I',t,o+4)[0],d+1)
    return 'leaf%x'%l
for m,(sn,sy,_,_) in M.items():
    if sys.argv[1].lower() not in m or sn==0xffff: continue
    b=p.stream(sn)[:sy]; o=4; cur=None
    while o<sy-2:
        n,k=struct.unpack_from('<HH',b,o); x=b[o+4:o+2+n]; o+=2+n; z=lambda a:x[a:].split(b'\0')[0].decode('latin1')
        if k in(0x110f,0x1110): cur=z(35); on=sys.argv[2] in cur; on and print(m.split('\\')[-1],cur)
        elif cur and on and k in(0x110b,0x1111,0x1106,0x1103,6): print('  ',hex(k),*( (struct.unpack_from('<i',x,0)[0],ty(struct.unpack_from('<I',x,4)[0]),z(8)) if k==0x110b else (struct.unpack_from('<i',x,0)[0],ty(struct.unpack_from('<I',x,4)[0]),z(10)) if k==0x1111 else (ty(struct.unpack_from('<I',x,0)[0]),z(6)) if k==0x1106 else ('',)))
