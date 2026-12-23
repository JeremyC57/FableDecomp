# amut.py ret|mask: amini.py with one deliberate mistake in the copy; every class must report differences
import capstone,struct,os,re,sys,itertools
sys.path[:0]=[os.environ['LT']+'/naming_batch']; import decl_check as DC
b=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',b,60)[0]; n=struct.unpack_from('<H',b,pe+6)[0]; so=pe+24+struct.unpack_from('<H',b,pe+20)[0]
SEC=[struct.unpack_from('<IIII',b,so+40*i+8) for i in range(n)]
def rd(va,l):
    for vs,v,rs,rp in SEC:
        if v<=va-0x400000<v+vs: return b[rp+va-0x400000-v:][:l]
C=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); DEL=0xbfe9bc; DF=0x7f000000; RET=0x7ffffff0; COPY=0x50000000
NAME={'??1CScriptThing@@UAE@XZ':0x4aa840,'??1CScriptGameResourceObjectScriptedThingBase@@UAE@XZ':0x7e74d0,'??3@YAXPAX@Z':DEL}
def copy(leaf):
    s,y=DC.read(os.environ['L']+'/d7/new.obj')
    for k,i in DC._key(s).items():
        if k[2]==leaf and k[1].startswith('.text'):
            r=bytearray(s[i]['raw'])
            for o,j,t in s[i]['rel']: struct.pack_into('<i',r,o,NAME[y[j]['name']]-(COPY+o+4))
            return bytes(r)
def run(entry,code,flags,mem0,this):
    M=dict(mem0); R=dict(eax=0x11111111,ecx=this,edx=0x22222222,esi=0x33333333,ebx=0x44444444,edi=0x55555555,ebp=0x66666666,esp=0x10000); ev=[]; F={}; blocks=set()
    def W(a,v): M[a]=v&0xffffffff
    def push(v): R['esp']-=4; W(R['esp'],v)
    push(flags); push(RET); pc=entry
    def ea(s):
        m=re.fullmatch(r'(byte|dword) ptr \[(.*)\]',s); t=0
        for x in m[2].replace('- ','+ -').split(' + '): t+=R[x] if x in R else int(x,0)
        return m[1],t&0xffffffff
    def get(s):
        if s in R: return R[s]
        if s.startswith(('byte','dword')):
            z,a=ea(s); v=M[a&~3] if (a&~3) in M else struct.unpack('<I',rd(a&~3,4))[0]; return v if z=='dword' else (v>>8*(a&3))&255
        return int(s,0)&0xffffffff
    def put(s,v):
        if s in R: R[s]=v&0xffffffff
        else: a=ea(s)[1]; W(a,v)
    for step in range(500):
        if pc==RET: break
        if pc in(DEL,DF):
            r=M[R['esp']]; R['esp']+=4; obj={a:v for a,v in M.items() if a>=0x20000}
            ev.append(('operator delete',hex(M[R['esp']])) if pc==DEL else ('DeleteFunc',hex(R['ecx']))); ev.append(tuple(sorted(obj.items()))); R['ecx']=0xdead0001; R['edx']=0xdead0002; R['eax']=0xdead0003; pc=r; continue
        c=code[pc-COPY:][:16] if COPY<=pc<COPY+len(code) else rd(pc,16); i=next(C.disasm(c,pc)); blocks.add(pc); o=[x.strip() for x in i.op_str.split(',')]; nx=pc+i.size; q=i.mnemonic
        if q=='push': push(get(o[0]))
        elif q=='pop': put(o[0],M[R['esp']]); R['esp']+=4
        elif q=='mov': put(o[0],get(o[1]))
        elif q=='add': put(o[0],get(o[0])+get(o[1]))
        elif q=='dec': put(o[0],get(o[0])-1)
        elif q=='test': F['z']=(get(o[0])&get(o[1]))==0
        elif q=='cmp': F['z']=get(o[0])==get(o[1])
        elif q in('je','jne'): nx=int(o[0],0) if F['z']==(q=='je') else nx
        elif q=='jmp': nx=int(o[0],0)
        elif q=='call': push(nx); nx=get(o[0])
        elif q=='ret': nx=M[R['esp']]; R['esp']+=4+(int(o[0],0) if o[0] else 0)
        else: raise SystemExit('? '+q+' '+i.op_str)
        pc=nx
    else: raise SystemExit('no end')
    return ev,{a:v for a,v in M.items() if a>=0x20000},R['eax'],R['esp'],[R[x] for x in('esi','ebx','edi','ebp')],blocks
for leaf,home,doff in(('??_GCScriptThing@@UAEPAXI@Z',0x4ab170,4),('??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z',0x7e7520,8)):
    code=copy(leaf); k=code
    code=code.replace(b'\x8b\xc6\x5e',b'\x8b\xc1\x5e') if sys.argv[1]=='ret' else code.replace(b'\xf6\x44\x24\x08\x01',b'\xf6\x44\x24\x08\x02')  # the mistake: another return value, or flag mask 2 in place of 1
    assert k!=code; print(leaf,'home 0x%08X, copy %d bytes'%(home,len(code.rstrip(b"\x90\xcc")))); bad=0; hb=set(); cb=set()
    for flags,(info,ref),owner in itertools.product((0,1,2,3,0xffffffff),((0,0),(1,1),(1,2),(1,7),(1,0)),(0,1,2) if doff==8 else (0,)):
        this=0x30000; m={this:0xaaaaaaaa,this+4:0xbbbbbbbb,this+8:0xcccccccc,this+12:0xdddddddd,this+16:0xeeeeeeee}
        if doff==8: m[this+4]=0x32000 if owner else 0; m[0x32000]=0x77777777; m[0x32004]=owner-1 & 0xff if owner else 0
        m[this+doff]=0x33000; m[this+doff+4]=0x31000 if info else 0; m[0x31000]=ref; m[0x31004]=DF; m[0x31008]=0x33000
        h=run(home,b'',flags,m,this); c=run(COPY,code,flags,m,this); hb|=h[5]; cb|=c[5]; same=h[:5]==c[:5]; bad+=not same
        if flags in(0,1,2) and ref in(0,1,2): print("  flags %d, %s%s: %s | returns %s | %s"%(flags,"" if doff==4 else ["no weak block, ","weak count 0, ","weak count 1, "][owner],'no block' if not info else 'count %d'%ref,', '.join(' '.join(e) for e in c[0][::2]) or 'no call','this' if c[2]==this else hex(c[2]),'SAME' if same else 'DIFFERENT'))
    print('  all runs same' if not bad else f'  {bad} DIFFERENT','; instructions reached: home',len(hb),'copy',len(cb))
