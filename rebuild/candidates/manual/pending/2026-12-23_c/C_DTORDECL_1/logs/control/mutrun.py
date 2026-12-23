# mutrun.py OBJECT FUNCTION [differs]: does the copy of FUNCTION in OBJECT do the same as the landed function at its home in Fable.exe?
# Runs the home (retail bytes) and the copy (bytes of the object, its calls and data linked by name to Fable.exe) over the same memory, in every state of the list,
# and compares: each DeleteFunc / operator delete call with its argument and the memory at that moment, all memory written, the return value (not for a destructor), esp, the saved registers.
# Then the control: the copy is changed at every place where its code can be changed (instruction taken out, branch turned / always / never, offset, constant or mask, call or data target), one place at a time; every change has to be reported.
# With `differs` the first part is expected to report a difference (the copy before the edit) and the control is left out.
# Env: FABLE_EXE = path of Fable.exe, LT = lane_tools (for naming_batch/decl_check.py, the object reader).
import capstone,struct,os,re,sys,itertools
sys.path[:0]=[os.environ['LT']+'/naming_batch']; import decl_check as DC
b=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',b,60)[0]; n=struct.unpack_from('<H',b,pe+6)[0]; so=pe+24+struct.unpack_from('<H',b,pe+20)[0]
IM=bytearray(0x1200000)
for i in range(n):
    vs,v,rs,rp=struct.unpack_from('<IIII',b,so+40*i+8); d=b[rp:rp+min(rs,vs or rs)]; IM[v:v+len(d)]=d
EV=0x400000+max(sum(struct.unpack_from('<IIII',b,so+40*i+8)[:2]) for i in range(n))
C=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); C.detail=True
DEL,DF,RET,COPY,THIS=0xbfe9bc,0x7f000000,0x7ffffff0,0x50000000,0x30000
FN={'??3@YAXPAX@Z':DEL,'??1CBaseClass@@UAE@XZ':0x99a2e0,'??1CBaseObject@@MAE@XZ':0x99a430,'??0CBaseObject@@IAE@XZ':0x99a380,'??1CScriptThing@@UAE@XZ':0x4aa840,
    '??1CScriptGameResourceObjectScriptedThingBase@@UAE@XZ':0x7e74d0,'??1CScriptGameResourceObjectMovieBase@@UAE@XZ':0x6e7b80}
DATA={'??_7CIsThingAlive@NScript@@6B@':0x12c32f0,'??_7CPredicateBase@NScript@@6B@':0x12c2ff4,'??_7CScriptGameResourceObjectMovieBase@@6B@':0x1260ef4}
# function: home, offset of the block pointer (Info) of the CCountedPointer, weak block at +4, takes flags, returns a value, delete targets for the control
CASE={'??_GCScriptThing@@UAEPAXI@Z':(0x4ab170,8,0,1,1),'??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z':(0x7e7520,12,1,1,1),'??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z':(0x6e7bd0,12,1,1,1),
      '??1CIsThingAlive@NScript@@UAE@XZ':(0xe241b0,12,0,0,0),'??0CScriptGameResourceObjectMovieBase@@QAE@XZ':(0x6e7b60,0,0,0,1)}
class Fault(Exception): pass
def copy(obj,leaf):
    s,y=DC.read(obj)
    for k,i in DC._key(s).items():
        if k[2]==leaf and k[1].startswith('.text'):
            r=bytearray(s[i]['raw'])
            for o,j,t in s[i]['rel']:
                q=y[j]['name']
                if t==20: struct.pack_into('<i',r,o,FN[q]-(COPY+o+4))
                else: struct.pack_into('<I',r,o,DATA[q]+struct.unpack_from('<I',r,o)[0])
            return bytes(r).rstrip(b'\x90\xcc')
    sys.exit('no such copy in the object')
def rd(M,a,l):
    o=bytearray()
    for x in range(a,a+l):
        if x in M: o.append(M[x])
        elif 0x400000<=x<EV: o.append(IM[x-0x400000])
        else: raise Fault('reads %#x'%x)
    return int.from_bytes(o,'little')
def run(entry,code,flags,mem0,value):
    M=dict(mem0); R=dict(eax=0x11111111,ecx=THIS,edx=0x22222222,esi=0x33333333,ebx=0x44444444,edi=0x55555555,ebp=0x66666666,esp=0x10000); ev=[]; F=dict(z=None); seen=set()
    for x in range(0xff00,0x10100): M[x]=0x5a
    def W(a,v,l=4):
        if not(0xf000<=a<0x10100 or 0x20000<=a<0x40000 or 0x1375000<=a<EV): raise Fault('writes %#x'%a)
        for i in range(l): M[a+i]=v>>8*i&255
    def push(v): R['esp']=R['esp']-4&0xffffffff; W(R['esp'],v)
    def pop(): v=rd(M,R['esp'],4); R['esp']=R['esp']+4&0xffffffff; return v
    if flags is not None: push(flags)
    push(RET); pc=entry
    def ea(s):
        m=re.fullmatch(r'(?:(byte|dword) ptr )?\[(.*)\]',s); t=0
        for x in m[2].replace('- ','+ -').split(' + '): t+=R[x] if x in R else int(x,0)
        return (1 if m[1]=='byte' else 4),t&0xffffffff
    def get(s):
        if s in R: return R[s]
        if '[' in s: z,a=ea(s); return rd(M,a,z)
        return int(s,0)&0xffffffff
    def put(s,v):
        if s in R: R[s]=v&0xffffffff
        else: z,a=ea(s); W(a,v&0xffffffff,z)
    obj=lambda: tuple(sorted((a,v) for a,v in M.items() if a>=0x20000))
    try:
        for step in range(400):
            if pc==RET: break
            if pc in(DEL,DF):
                r=pop(); ev.append(('operator delete',rd(M,R['esp'],4)) if pc==DEL else ('DeleteFunc',R['ecx'])); ev.append(obj()); R['ecx'],R['edx'],R['eax']=0xdead0001,0xdead0002,0xdead0003; pc=r; continue
            if COPY<=pc<COPY+len(code): c=code[pc-COPY:][:16]
            elif 0x401000<=pc<0x1230000: c=bytes(IM[pc-0x400000:][:16])
            else: raise Fault('runs at %#x'%pc)
            i=next(C.disasm(c,pc),None)
            if i is None: raise Fault('no instruction')
            seen.add(pc); o=[x.strip() for x in i.op_str.split(',')]; nx=pc+i.size; q=i.mnemonic
            if q=='push': push(get(o[0]))
            elif q=='pop': put(o[0],pop())
            elif q=='mov': put(o[0],get(o[1]))
            elif q=='lea': put(o[0],ea(o[1])[1])
            elif q=='add': put(o[0],get(o[0])+get(o[1]))
            elif q=='xor': put(o[0],get(o[0])^get(o[1])); F['z']=get(o[0])==0
            elif q=='inc': put(o[0],get(o[0])+1); F['z']=get(o[0])==0
            elif q=='dec': put(o[0],get(o[0])-1); F['z']=get(o[0])==0
            elif q=='test': F['z']=(get(o[0])&get(o[1]))==0
            elif q=='cmp': F['z']=get(o[0])==get(o[1])
            elif q in('je','jne'): nx=int(o[0],0) if F['z']==(q=='je') else nx
            elif q=='jmp': nx=get(o[0])
            elif q=='call': push(nx); nx=get(o[0])
            elif q=='ret': nx=pop(); R['esp']+=int(o[0],0) if o[0] else 0; R.update(ecx=0xdead0004,edx=0xdead0005) if nx!=RET else None   # a called function may leave anything in ecx and edx
            elif q=='nop': pass
            else: raise Fault('instruction '+q)
            pc=nx
        else: raise Fault('no end')
    except Fault as e: return ('fault',str(e)),ev,seen,M,R
    return (tuple(ev),obj(),R['eax'] if value else None,R['esp'],R['esi'],R['ebx'],R['edi'],R['ebp']),ev,seen,M,R
def states(info,weak,flag):
    FL=[None] if not flag else [0,1,2,3,4,8,16,32,64,128,0x100,0x101,0xffffffff,0xfffffffe]
    for f,(blk,ref),w in itertools.product(FL,((0,0),(1,1),(1,2),(1,7),(1,0)) if info else ((0,0),),(None,0,1) if weak else (None,)):
        m={}
        def dw(a,v):
            for i in range(4): m[a+i]=v>>8*i&255
        for a in range(THIS-0x20,THIS+0x40,4): dw(a,0xa0000000+a)
        if info: dw(THIS+info-4,0x33000); dw(THIS+info,0x31000 if blk else 0); dw(0x31000,ref); dw(0x31004,DF); dw(0x31008,0x33000)
        if weak: dw(THIS+4,0 if w is None else 0x32000); dw(0x32000,THIS); dw(0x32004,w or 0)
        yield (f,'no block' if not blk else 'count %d'%ref,'' if not weak else ', no weak block' if w is None else ', weak count %d'%w),m
TWIN=[]
def body(a):   # the instructions of a landed function with absolute targets, up to its end
    o=[]
    for i in C.disasm(bytes(IM[a-0x400000:][:200]),a):
        if i.mnemonic=='int3': break
        o.append((i.mnemonic,re.sub(r'^0x[0-9a-f]+$',lambda m: hex(int(m[0],0)-a) if a<=int(m[0],0)<a+200 else m[0],i.op_str)))
        if i.mnemonic in('ret','jmp'): break
    return o
def places(code):   # (offset, text, what is changed, changed bytes)
    at=0
    for i in C.disasm(code,0):
        t=(i.mnemonic+' '+i.op_str).strip(); z=i.size; e=i.encoding; g=lambda w,x: (at0,t,w,code[:at0]+x+code[at0+z:])
        at0=i.address; r=code[at0:at0+z]; yield g('taken out',b'\x90'*z)
        if r[0] in(0x74,0x75): yield g('branch turned',bytes([r[0]^1])+r[1:]); yield g('branch always',b'\xeb'+r[1:]); yield g('branch lands 1 instruction late',r[:1]+bytes([r[1]+next(C.disasm(code[at0+z+r[1]:],0)).size]))
        if r[0] in(0xe8,0xe9):
            own=(COPY+at0+5+struct.unpack_from('<i',r,1)[0])&0xffffffff
            for k,v in FN.items():
                if v==own: continue
                if body(v)==body(own): TWIN.append((at0,t,k,own,v)); continue
                yield g('target '+k,r[:1]+struct.pack('<i',v-(COPY+at0+5)))
            continue
        if e.disp_offset and e.disp_size:
            o,s=e.disp_offset,e.disp_size
            for d in(4,-4,1,-1): v=int.from_bytes(r[o:o+s],'little',signed=True)+d; yield g('offset %+d'%d,r[:o]+v.to_bytes(s,'little',signed=True)+r[o+s:])
        if r[0] in(0x8b,0x89,0xc7) and (r[1]>>6==3 or r[1]>>6==0 and r[1]&7 not in(4,5)):   # register to register, or [register] without an offset: another register
            for q in(0,1,2,3,6,7): 
                if q!=r[1]&7: yield g('register '+('eax','ecx','edx','ebx','','','esi','edi')[q],r[:1]+bytes([r[1]&0xf8|q])+r[2:])
        if e.imm_offset and e.imm_size and r[0] not in(0x74,0x75):
            o,s=e.imm_offset,e.imm_size; v=int.from_bytes(r[o:o+s],'little')
            for bit in range(8*s): yield g('constant bit %d'%bit,r[:o]+(v^1<<bit).to_bytes(s,'little')+r[o+s:])
        if r[0]==0xc2 or r[0]==0xc3: yield g('ret with no bytes',b'\xc3'+b'\x90'*(z-1)) if r[0]==0xc2 else g('taken out',b'\x90')
    return
obj,leaf=sys.argv[1:3]; home,info,weak,flag,value=CASE[leaf]; code=copy(obj,leaf); ST=list(states(info,weak,flag))
print(f'{leaf}\nobject {os.path.basename(obj)}, home 0x{home:08X}, copy {len(code)} bytes, {len(ST)} states'); H=[]; bad=[]; hs=set(); cs=set()
txt=lambda ev: ', '.join('%s %#x'%e for e in ev[::2]) or 'no call'
for d,m in ST:
    h=run(home,b'',d[0],m,value); c=run(COPY,code,d[0],m,value); assert h[0][0]!='fault',(d,h[0]); H.append((m,d,h[0])); hs|=h[2]; cs|=c[2]; same=h[0]==c[0]
    if not same: bad.append(d)
    if d[0] in(None,0,1,2): print('  %s%s%s: %s | home: %s'%('' if d[0] is None else 'flags %d, '%d[0],d[1],d[2],txt(c[1]) if c[0][0]!='fault' else c[0],'the same' if same else 'DIFFERENT: '+txt(h[1])))
print(f'  {len(ST)-len(bad)} of {len(ST)} states the same; copy: {len([p for p in cs if p>=COPY])} of {len(list(C.disasm(code,0)))} instructions ran')
hl={i.address for i in C.disasm(bytes(IM[home-0x400000:][:200]),home)}; end=max(hs&{x for x in hs if home<=x<home+200}); print(f'  home: {len([x for x in hs if home<=x<=end])} of {len([x for x in hl if x<=end])} instructions ran')
if len(sys.argv)>3: sys.exit(0 if bad else 'expected a difference')
if bad: sys.exit('DIFFERENT')
tot=miss=0; seen=set(); last=None
print('Control: one change at a time, first state that reports it')
for at,t,w,x in places(code):
    if x in seen: continue
    seen.add(x); k=0
    for m,d,h in H:
        if run(COPY,x,d[0],m,value)[0]!=h: k='%s%s%s'%('' if d[0] is None else 'flags %d, '%d[0],d[1],d[2]); break
    tot+=1; miss+=not k
    print('  %#04x %-32s %-40s %s'%(at,t,w,k or 'NOT FOUND'))
for at,t,k,o,v in TWIN: print(f'  {at:#04x} {t}: target {k} (0x{v:08X}) is no mistake and is not counted: its body has the same instructions and targets as 0x{o:08X}, one by one')
print(f'{tot} changes at {len(list(C.disasm(code,0)))} instructions, {tot-miss} reported, {miss} not found'); sys.exit(1 if miss else 0)
