"""emu33.py: the 33 unused copies of CThing::GetTC<CTCVillageMember> (objects of HEAD's text) against the home 0x00660DD8 in Fable.exe, both run in an emulator on the same memory."""
import sys,glob,os,struct,random,collections
N=os.path.dirname(os.path.abspath(__file__))+'/';S=N.split('lanes/')[0]
sys.path[:0]=[N+'uc_py',N+'ai']
import cmpo
from unicorn import *; from unicorn.x86_const import *
from capstone import Cs,CS_ARCH_X86,CS_MODE_32
Y='??$GetTC@VCTCVillageMember@@@CThing@@QAE_NPAPAVCTCVillageMember@@@Z';HOME=0x660dd8;LB=0x40f020;COPY=0x3000000;MEM=0x5000000;STK=0x6000000;RET=0x7000000
d=open(S+'dl/game/Fable The Lost Chapters/Fable.exe','rb').read();pe=struct.unpack_from('<I',d,0x3c)[0];ns=struct.unpack_from('<H',d,pe+6)[0];oh=struct.unpack_from('<H',d,pe+20)[0]
u=Uc(UC_ARCH_X86,UC_MODE_32);u.mem_map(0x400000,0x1400000)
for i in range(ns):
    _,vs,va,rs,rp=struct.unpack_from('<8sIIII',d,pe+24+oh+40*i);u.mem_write(0x400000+va,d[rp:rp+rs])
for a,n in((COPY,0x1000),(MEM,0x10000),(STK,0x10000),(RET,0x1000)):u.mem_map(a,n)
md=Cs(CS_ARCH_X86,CS_MODE_32);md.detail=True;seen=set()
u.hook_add(UC_HOOK_CODE,lambda u,a,n,x:seen.add(a))
REG=(UC_X86_REG_EBX,UC_X86_REG_ESI,UC_X86_REG_EDI,UC_X86_REG_EBP)
def run(f,mem):
    u.mem_write(MEM,mem);u.mem_write(STK,b'\x5a'*0x10000);sp=STK+0x8000;u.mem_write(sp,struct.pack('<II',RET,MEM+0x8000))
    for i,r in enumerate(REG):u.reg_write(r,0x11110000+i)
    u.reg_write(UC_X86_REG_EAX,0xdeadbeef);u.reg_write(UC_X86_REG_EDX,0xcafebabe);u.reg_write(UC_X86_REG_ECX,MEM+0x100);u.reg_write(UC_X86_REG_ESP,sp)
    seen.clear()
    try:u.emu_start(f,RET,0,3000)
    except UcError as e:return('fault',str(e))
    return(u.reg_read(UC_X86_REG_EIP)==RET,u.reg_read(UC_X86_REG_EAX)&255,u.reg_read(UC_X86_REG_ESP)-sp,tuple(u.reg_read(r) for r in REG),bytes(u.mem_read(MEM,0x10000)),bytes(u.mem_read(sp,0x7000)))
R=random.Random(1);T=[]
def case(kind):
    m=bytearray(R.randbytes(0x10000));t=0x100;bit=kind!='absent';w=struct.unpack_from('<I',m,t+0x24)[0];w=w|8 if bit else w&~8;struct.pack_into('<I',m,t+0x24,w)
    low=R.sample(range(0,0x23),R.randint(0,4));high=R.sample(range(0x24,0x113),R.randint(1,4))
    k=sorted({'present':low+[0x23]+R.choice([[],high]),'absent':low+R.choice([[],[0x23]])+R.choice([[],high]),'end':low,'greater':low+high}[kind])
    for i,x in enumerate(k):struct.pack_into('<II',m,0x2000+8*i,x,R.getrandbits(32))
    struct.pack_into('<III',m,t+0x44,MEM+0x2000,MEM+0x2000+8*len(k),MEM+0x2100);return bytes(m)
for kind in('present','absent','end','greater'):
    for i in range(50):T.append((kind,case(kind)))
c=0x660dd8+0xc;tgt=c+5+struct.unpack('<i',bytes(u.mem_read(c+1,4)))[0];c2=HOME+0x25;lb=c2+5+struct.unpack('<i',bytes(u.mem_read(c2+1,4)))[0]
print('home 0x%08X calls 0x%08X (bitset test) and 0x%08X (LowerBound)'%(HOME,tgt,lb));LB=lb
hb=set();H=[]
for k,m in T:
    H.append(run(HOME,m));hb|={a for a in seen if HOME<=a<HOME+75}
al=[i.address for i in md.disasm(bytes(u.mem_read(HOME,75)),HOME)];print('home: %d of %d instructions run; results per case: %s'%(len(hb),len(al),{k:dict(collections.Counter((h[0],h[1]) for (q,_),h in zip(T,H) if q==k)) for k in('present','absent','end','greater')}))
def put(b,rel):
    b=bytearray(b)
    for a,s,_ in rel:assert 'LowerBound' in str(s),s;struct.pack_into('<i',b,a,LB-(COPY+a+4))
    return bytes(b)
def same(b):
    u.mem_write(COPY,b'\xcc'*0x200);u.mem_write(COPY,b);u.ctl_remove_cache(COPY,COPY+0x200)
    n=0;s=set()
    for (k,m),h in zip(T,H):
        n+=run(COPY,m)==h;s|={a for a in seen if COPY<=a<COPY+len(b)}
    return n,s
G=collections.defaultdict(list)
for o in sorted(glob.glob(sys.argv[1]+'/*.obj')):
    q=cmpo.fns(o).get(Y)
    if q:G[q].append(os.path.basename(o)[:8])
bad=0
for (b,rel),l in sorted(G.items(),key=lambda x:len(x[0][0])):
    p=put(b,rel);n,s=same(p);I=list(md.disasm(p,COPY));bad+=n!=len(T);print('copy %d bytes, %d objects (%s): same %d of %d runs, %d of %d instructions run'%(len(b),len(l),' '.join(l),n,len(T),len(s),len(I)))
    P=Q=0;left=[]
    for i in I:                                            # control: each instruction once by NOPs; each conditional jump turned round; each constant or offset changed by one bit
        o=i.address-COPY;V=[('NOP',p[:o]+b'\x90'*i.size+p[o+i.size:])]
        if i.mnemonic in('je','jle','jne','jg'):V.append(('turned',p[:o]+bytes([p[o]^1])+p[o+1:]))
        for off,sz in((i.disp_offset,i.disp_size),(i.imm_offset,i.imm_size)):
            if off and i.mnemonic[0]!='j' and i.mnemonic!='call':V.append(('bit',p[:o+off]+bytes([p[o+off]^4])+p[o+off+1:]))
        for w,v in V:
            P+=1
            if same(v)[0]<len(T):Q+=1
            else:left.append('+%x %s %s (%s)'%(o,i.mnemonic,i.op_str,w))
    print('  errors planted %d, noticed %d; not noticed: %s'%(P,Q,'; '.join(left) or 'none'))
print('objects',sum(map(len,G.values())),'shapes that differ',bad);sys.exit(bool(bad))
