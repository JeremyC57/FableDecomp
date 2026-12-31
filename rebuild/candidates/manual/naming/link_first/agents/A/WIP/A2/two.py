"""two.py OBJ HOLDER COPY HOLDERHOME COPYHOME [N] : lines around the reference in the object's copy and in Fable.exe, and how often each body names it"""
import sys,os,struct
exec(open(os.environ['KEEP']+'/prove2.py').read().split("def selfs")[0])
from capstone import Cs,CS_ARCH_X86,CS_MODE_32
obj,HP,CP_,hh,ch=sys.argv[1:6];n=int(sys.argv[6]) if len(sys.argv)>6 else 3
md=Cs(CS_ARCH_X86,CS_MODE_32);s,y=DC.read(obj)
y0=[z for z in y.values() if HP in z['name'] and z['sec']>0 and z['cls']==2][0];sc=s[y0['sec']-1];rel={o:(y[x]['name'],t) for o,x,t in sc['rel']}
def show(code,base,mark,names):
    L=[];
    for i in md.disasm(code,base):
        o=i.address-base; r=[names[k] for k in names if o<=k<o+i.size]
        L.append((o,'%s %s'%(i.mnemonic,i.op_str)+('   ; '+r[0] if r else ''),bool(r and mark in r[0])))
        if i.mnemonic=='ret': break
    hit=[k for k,l in enumerate(L) if l[2]]
    return L,hit
L1,h1=show(sc['raw'],0,CP_,{o:v[0] for o,v in rel.items()})
b=int(hh,16);end=0x100;code=rd(b,end);L2,_=show(code,b,'zzz',{})
size=L2[-1][0]+4; names={}
for k in range(size-3):
    w=struct.unpack_from('<I',code,k)[0]
    if w==int(ch,16): names[k]='0x%s'%ch.upper()
L2,h2=show(code,b,'0x'+ch.upper(),names)
print('copy names it',len([1 for v in rel.values() if CP_ in v[0]]),'time(s); landed row 0x%s names 0x%s'%(hh.upper(),ch.upper()),len(names),'time(s)')
for t,L,h in(('copy',L1,h1),('Fable.exe',L2,h2)):
    for k in h:
        for o,x,m in L[max(0,k-n):k+n+1]: print('  %-9s +%02x %s'%(t,o,x[:110]))
