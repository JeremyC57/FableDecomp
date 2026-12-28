#!/usr/bin/env python3
"""emu_reset.py --exe Fable.exe OBJ : CCountedPointer<NUISystem::CComponent>::Reset, home 0x00429C6F (with ReleaseData 0x004291DE, which it calls) against
the copy in OBJ, on valid counted pointers. Old counter: none, 1, 2, 3. New data: null, another object, the same object. operator new: gives memory, gives null.
Each run records in order: the old object's delete function with its argument, operator delete with its argument and the block's three words at that moment,
operator new with its size. Compared: this record, the pointer's two words with the words round them, the old block when it lives on, the new block, esi/edi/ebx/ebp/esp. Beside the
comparison each run is checked against what Reset has to do. Control: one mistake at a time in the copy (each branch turned round, each constant and
displacement raised by 4, each call left out); every one must be found. Nothing of Fable.exe is written or shown."""
import sys,struct,argparse
from unicorn import *; from unicorn.x86_const import *
import capstone
A=argparse.ArgumentParser(); A.add_argument('--exe',required=True); A.add_argument('obj'); O=A.parse_args()
NAME='?Reset@?$CCountedPointer@VCComponent@NUISystem@@@@QAEXPAVCComponent@NUISystem@@@Z'
HOME,NEW,DEL,DELDATA=0x00429C6F,0x00BFEA1A,0x00BFE9BC,0x00428B10
EXT={'??2@YAPAXI@Z':NEW,'??3@YAXPAX@Z':DEL,'?DeleteData@?$CCountedPointer@VCComponent@NUISystem@@@@SIXPAX@Z':DELDATA}
CODE,STK,MEM,SENT=0x20000000,0x30000000,0x40000000,0x7fff0000
OBJ,OLD,NEXT,OLDBLK,NEWBLK,OLDFN=MEM+0x100,MEM+0x200,MEM+0x300,MEM+0x400,MEM+0x500,0x7fff1000
def exe():
    d=open(O.exe,'rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n,=struct.unpack_from('<H',d,pe+6); oh,=struct.unpack_from('<H',d,pe+20); b,=struct.unpack_from('<I',d,pe+52)
    def rd(a,k):
        for i in range(n):
            vs,va,rs,rp=struct.unpack_from('<IIII',d,pe+24+oh+40*i+8)
            if va<=a-b<va+max(vs,rs): return d[rp+a-b-va:rp+a-b-va+k]
        raise SystemExit('no section for %08x'%a)
    return rd
def copy():
    d=open(O.obj,'rb').read(); ns,_,sp,n=struct.unpack_from('<HIII',d,2); st=sp+18*n
    def nm(i):
        r=d[sp+18*i:sp+18*i+8]
        if r[:4]==b'\0\0\0\0': o=struct.unpack('<I',r[4:])[0]; return d[st+o:d.index(b'\0',st+o)].decode('latin-1')
        return r.rstrip(b'\0').decode('latin-1')
    i=0
    while i<n:
        v,s,t,c,x=struct.unpack_from('<IhHBB',d,sp+18*i+8)
        if s>0 and nm(i)==NAME: break
        i+=1+x
    else: raise SystemExit('no copy of Reset in the object')
    h=struct.unpack_from('<IIIIIIHHI',d,20+40*(s-1)+8+0); size,raw,rel,nr=h[2],h[3],h[4],h[6]
    c=bytearray(d[raw:raw+size])
    for k in range(nr):
        o,y,ty=struct.unpack_from('<IIH',d,rel+10*k); a=EXT[nm(y)]; w,=struct.unpack_from('<I',c,o)
        struct.pack_into('<I',c,o,(w+a-(CODE+o+4 if ty==0x14 else 0))&0xffffffff)
    return bytes(c)
rd=exe(); HB={HOME:rd(HOME,59),0x004291DE:rd(0x004291DE,44)}; CB=copy()
def run(start,parts,count,data,newok):
    u=Uc(UC_ARCH_X86,UC_MODE_32); ev=[]; seen=set()
    for b,s in ((0x400000,0x1000000),(CODE,0x1000),(STK,0x10000),(MEM,0x1000),(SENT,0x10000)): u.mem_map(b,s)
    for a,c in parts.items(): u.mem_write(a,c)
    u.mem_write(MEM,b'\xcd'*0x1000); w=lambda a,*v: u.mem_write(a,struct.pack('<%dI'%len(v),*[x&0xffffffff for x in v])); r=lambda a,k: struct.unpack('<%dI'%k,u.mem_read(a,4*k))
    w(OBJ,OLD if count else 0,OLDBLK if count else 0)
    if count: w(OLDBLK,count,OLDFN,OLD)
    new={0:0,1:NEXT,2:OLD}[data]; sp=STK+0x8000; w(sp,SENT,new); R={UC_X86_REG_EBX:0x11111111,UC_X86_REG_ESI:0x22222222,UC_X86_REG_EDI:0x33333333,UC_X86_REG_EBP:0x44444444}
    for k,v in R.items(): u.reg_write(k,v)
    u.reg_write(UC_X86_REG_ESP,sp); u.reg_write(UC_X86_REG_ECX,OBJ)
    def hook(m,a,s,_):
        e=m.reg_read(UC_X86_REG_ESP)
        if any(b<=a<b+len(c) for b,c in parts.items()): seen.add(a); return
        ret,arg=struct.unpack('<II',m.mem_read(e,8)); res=0
        if a==OLDFN: ev.append(('delete function',m.reg_read(UC_X86_REG_ECX)))
        elif a==DEL: ev.append(('operator delete',arg)+(struct.unpack('<3I',m.mem_read(arg,12)) if arg==OLDBLK else ())); w(OLDBLK,0xdddddddd,0xdddddddd,0xdddddddd) if arg==OLDBLK else None
        elif a==NEW: ev.append(('operator new',arg)); res=NEWBLK if newok else 0
        else: ev.append(('stray',a)); m.emu_stop(); return
        for g in (UC_X86_REG_ECX,UC_X86_REG_EDX): m.reg_write(g,0xbad0bad0)
        m.reg_write(UC_X86_REG_EAX,res); m.reg_write(UC_X86_REG_ESP,e+4); m.reg_write(UC_X86_REG_EIP,ret)
    u.hook_add(UC_HOOK_CODE,hook)
    try: u.emu_start(start,SENT,count=2000)
    except UcError as x: ev.append(('fault',str(x)))
    if u.reg_read(UC_X86_REG_EIP)!=SENT: ev.append(('no return',))
    return (ev,r(OBJ-16,12),r(OLDBLK,3),r(NEWBLK,3),tuple(u.reg_read(k) for k in R),u.reg_read(UC_X86_REG_ESP)-sp),seen,new
CASES=[(c,d,k) for c in (0,1,2,3) for d in (0,1,2) for k in (1,0)]
def right(x,c,new,k):
    ev,o,old,nb,reg,sp=x; E=[]
    if c==1: E=[('delete function',OLD),('operator delete',OLDBLK,0,OLDFN,OLD)]
    if new: E.append(('operator new',12))
    CD=(0xcdcdcdcd,)*3; OB=CD if c==0 else (0xdddddddd,)*3 if c==1 else (c-1,OLDFN,OLD)
    return ev==E and o==(0xcdcdcdcd,)*4+(new,NEWBLK if new and k else 0)+(0xcdcdcdcd,)*6 and old==OB and nb==((1,DELDATA,new) if new and k else CD) and reg==(0x11111111,0x22222222,0x33333333,0x44444444) and sp==8
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); md.detail=True
def blocks(parts):
    L=set()
    for b,c in parts.items():
        L.add(b)
        for i in md.disasm(c,b):
            if i.mnemonic[0]=='j':
                L.add(i.operands[0].imm)
                if i.address+i.size<b+len(c): L.add(i.address+i.size)
    return L
CP={CODE:CB}; hs=set(); cs=set(); bad=0
for c,d,k in CASES:
    h,s1,new=run(HOME,HB,c,d,k); q,s2,_=run(CODE,CP,c,d,k); hs|=s1; cs|=s2
    same=h==q; ok=right(h,c,new,k) and right(q,c,new,k); bad+=not(same and ok)
    print('old count %s  new data %-12s new gives %-6s  home and copy %s, as Reset has to do: %s; delete function %d, operator delete %d, operator new %d'%(c or '-',('null','other object','same object')[d],'memory' if k else 'null','same' if same else 'DIFFER','yes' if ok else 'NO',*[sum(e[0]==n for e in q[0]) for n in('delete function','operator delete','operator new')]))
bh,bc=blocks(HB),blocks(CP)
print('runs %d, wrong %d; blocks run: home with ReleaseData %d of %d, copy %d of %d'%(len(CASES),bad,len(bh&hs),len(bh),len(bc&cs),len(bc)))
def wrong(c): return any(run(CODE,{CODE:c},*q)[0]!=run(HOME,HB,*q)[0] for q in CASES)
J={'je':'jne','jne':'je'}; n=f=0
for i in md.disasm(CB,CODE):
    o=i.address-CODE; M=[]
    if i.mnemonic in J: M.append(('branch turned round',0,bytes([i.bytes[0]^1])))
    elif i.mnemonic=='call': M.append(('call left out',0,b'\x90'*i.size))
    elif i.mnemonic!='jmp':
        for what,p,z in (('constant',i.imm_offset,i.imm_size),('displacement',i.disp_offset,i.disp_size)):
            if z: v=int.from_bytes(i.bytes[p:p+z],'little'); M.append((what+' raised by 4',p,((v+4)&((1<<8*z)-1)).to_bytes(z,'little')))
        if i.mnemonic=='dec': M.append(('left out',0,b'\x90'*i.size))
    for w_,p,b in M:
        c=bytearray(CB); c[o+p:o+p+len(b)]=b; n+=1; x=wrong(bytes(c)); f+=x
        print('mistake +%02x %-5s %-22s %s'%(o,i.mnemonic,w_,'found' if x else 'NOT FOUND'))
print('mistakes found %d of %d'%(f,n)); sys.exit(1 if bad or f!=n else 0)
