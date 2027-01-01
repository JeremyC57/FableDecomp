"""objmut.py N [ROW..] : planted mistakes in the compiled copies that this kit cures. For each pair (row, home) N changes in the machine code of the copy inside the row's object: a conditional jump turned round,
a number of an instruction changed by 1, a store left out. The row's test is run with the changed object and has to fail. result w/omut/RES.tsv : row, home, offset, old instruction, change, result"""
import sys,os,re,struct,random,subprocess,collections,shutil
import capstone; from capstone import x86
S=os.environ['S']; n=int(sys.argv[1]); only=sys.argv[2:]; st='w/USED3A/'; D='w/omut/'; os.makedirs(D+'o',exist_ok=True)
P=[]; on=False
for l in open(S+'/keep/ED6/U3/cmphead.txt'):
    if l.startswith('##'): on='CURED' in l; continue
    if on:
        f=l.split()
        if "'EQUAL')" in l.split('HEAD')[0] and "('used0'" not in l.split('HEAD')[0]: P.append((f[0],f[1]))
P+=[('00841fc0','00841de0'),('00cab370','00ca7780'),('00cac070','00ca7780'),('00b812f0','00b806e0'),('00b814b0','00b806e0'),('00b81640','00b806e0'),('0048e072','0048de44')]+[('00bd3070',h) for h in '00ba9360 00ba95d0 00ba9830 00ba9a70'.split()]
SY={}
for l in open(st+'own.txt'):
    f=l.split()
    if len(f)>5: SY[f[0],f[4]]=f[-1]
P=[p for p in P if p in SY and (not only or p[0] in only) and p[0] not in('009b7b10','005c4f42')]
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); md.detail=True
def sect(b,sym):
    ns,=struct.unpack_from('<H',b,2); sp,nsym=struct.unpack_from('<II',b,8); opt,=struct.unpack_from('<H',b,16); so=sp+18*nsym; i=0
    while i<nsym:
        e=b[sp+18*i:sp+18*i+18]; nm=e[:8]; s=(b[so+struct.unpack('<I',nm[4:])[0]:].split(b'\0',1)[0] if nm[:4]==b'\0\0\0\0' else nm.rstrip(b'\0')).decode('latin1'); v,sn,ty,sc,na=struct.unpack('<IhHBB',e[8:])
        if re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)==re.sub(r'\?A0x[0-9a-f]{8}','?A0x',sym) and sn>0:
            h=20+opt+40*(sn-1); sz,rp,rl,ln,nr=struct.unpack_from('<IIIIH',b,h+16); R={struct.unpack_from('<I',b,rl+10*k)[0] for k in range(nr)}; return rp+v,sz-v,{r-v for r in R}
        i+=1+na
    raise KeyError(sym)
random.seed(11); res=[]; c=collections.Counter()
for a,h in P:
    b=bytearray(open(st+'on/obj/%s.obj'%a,'rb').read()); o,sz,R=sect(b,SY[a,h]); sz=next((int(l.split()[3]) for l in open(st+'own.txt') if l.split()[0]==a and l.split()[4:5]==[h]),sz); code=bytes(b[o:o+sz]); M=[]
    for i in md.disasm(code,0):
        q=set(range(i.address,i.address+i.size))&R
        if i.mnemonic[0]=='j' and i.mnemonic!='jmp' and i.bytes[0]!=0xe3: M.append((i,'jump turned round',i.address+(1 if i.bytes[0]==0x0f else 0),bytes([(i.bytes[1] if i.bytes[0]==0x0f else i.bytes[0])^1]))); continue
        if i.reg_name(i.operands[0].reg) in('esp','ebp') if i.operands and i.operands[0].type==x86.X86_OP_REG else False: continue
        if i.imm_size==1 and i.mnemonic in('cmp','add','sub','mov','and','shl','sar','shr','push','imul') and not any(r in q for r in range(i.address+i.imm_offset-3,i.address+i.imm_offset+1)): M.append((i,'number + 1',i.address+i.imm_offset,bytes([(i.bytes[i.imm_offset]+1)&255])))
        elif i.mnemonic in('mov','fstp') and i.operands and i.operands[0].type==x86.X86_OP_MEM and i.operands[0].mem.base and i.reg_name(i.operands[0].mem.base) not in('esp','ebp') and not q and i.mnemonic=='mov': M.append((i,'store left out',i.address,b'\x90'*i.size))
        elif i.disp_size==1 and i.mnemonic in('mov','lea','fld','fadd','fmul','movzx','cmp') and i.reg_name(next(x.mem.base for x in i.operands if x.type==x86.X86_OP_MEM)) not in('esp','ebp'): M.append((i,'offset + 4',i.address+i.disp_offset,bytes([(i.bytes[i.disp_offset]+4)&255])))
    random.shuffle(M); K=collections.Counter(); sel=[]
    for m in M:
        if len(sel)<n and K[m[1]]<max(1,(n+1)//2): K[m[1]]+=1; sel.append(m)
    for i,w,at,new in sel:
        x=bytearray(b); x[o+at:o+at+len(new)]=new; open(D+'o/%s.obj'%a,'wb').write(x); open(D+'rows','w').write(a+'\n'); open(D+'t.tsv','w').close()
        q=subprocess.Popen(['python3','-B','testchk.py',D+'rows',D+'o',D+'t.tsv',st[:-1]],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL,start_new_session=True,env=dict(os.environ,NAMES1_T='tom'))
        try: q.wait(25); z=open(D+'t.tsv').read().split('\t'); r=z[1] if len(z)>1 else '?'
        except subprocess.TimeoutExpired: os.killpg(q.pid,9); r='NO END (stopped after 25 s)'
        res.append((a,h,'%x'%i.address,i.mnemonic+' '+i.op_str,w,r)); c[r]+=1
        open(D+'RES.tsv','w').write(''.join('\t'.join(y)+'\n' for y in res))
    print(a,h,len(M),[r[5][:6] for r in res[-len(sel):]] if sel else '-'); sys.stdout.flush()
print(c)
