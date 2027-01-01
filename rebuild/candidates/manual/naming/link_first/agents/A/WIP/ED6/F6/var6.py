"""var6.py : wrong variants for C_USED_6 -> w/F6/var.tsv: the machine code of each row's own function and of the constructor copy that it uses (every jump turned, every number changed, every place moved, every call left out),
and the deleter of Fable.exe in the test itself (0x00429F43, source of ~CAction) changed"""
import sys,os,shutil,re; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *; import capstone; from capstone import x86
N=S+'/lanes/ED2/n1/'; V=N+'w/F6/va/'; shutil.rmtree(V,ignore_errors=True); shutil.copytree(N+'w/F6/st',V); md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); md.detail=True; out=open(N+'w/F6/var.tsv','w'); cn=collections.Counter()
def run(a):
    e=dict(os.environ,KEEP=S+'/keep/ED7',FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1],W=W[:-1]); r=subprocess.run(['python3','-B',S+'/keep/ED6/U3/tests/tt7.py',V[:-1],a],capture_output=True,text=True,env=e,stdin=subprocess.DEVNULL,timeout=120).stdout; return re.search(r'^   (\w+)',r,re.M)[1] if re.search(r'^   (\w+)',r,re.M) else '?'
def put(*x): cn[x[-1]]+=1; out.write('\t'.join(x)+'\n'); out.flush()
CT='??0?$CCountedPointer@VCAction@NUISystem@@@@QAE@PAVCAction@NUISystem@@@Z'
for a in '0042aa29 005791e5 0056f615 00559230 00559700 0055a890 00540620 0053da30 0055ef00'.split():
    p=N+'w/F6/o/%s.obj'%a; b=open(p,'rb').read(); o=Ob(p); q=[LEAF[a]]+([CT] if CT in o.fn and CT!=LEAF[a] else [])
    for n in q:
        d,R,sc,v=o.code(n); k=20+40*(sc-1); base=struct.unpack_from('<I',b,k+20)[0]+v; rel={x for p_,_,_ in R for x in range(p_,p_+4)}; M=[]
        for i in md.disasm(d,0):
            z=range(i.address,i.address+i.size); esp=i.operands and i.operands[0].type==x86.X86_OP_REG and i.reg_name(i.operands[0].reg)=='esp'
            if i.bytes[0]&0xf0==0x70: M.append((i,'jump turned round',i.address,bytes([i.bytes[0]^1])))
            elif i.bytes[0]==0x0f and i.bytes[1]&0xf0==0x80: M.append((i,'jump turned round',i.address+1,bytes([i.bytes[1]^1])))
            elif i.mnemonic=='call' and not esp: M.append((i,'call left out',i.address,b'\x90'*i.size))
            elif i.imm_offset and not esp and i.mnemonic!='ret' and i.address+i.imm_offset not in rel: M.append((i,'number changed by 1',i.address+i.imm_offset,bytes([i.bytes[i.imm_offset]^1])))
            elif i.disp_offset and i.address+i.disp_offset not in rel and '[esp' not in i.op_str and '[ebp' not in i.op_str: M.append((i,'place 4 further',i.address+i.disp_offset,bytes([(i.bytes[i.disp_offset]+4)&255])))
        for i,w,at,new in M:
            x=bytearray(b); x[base+at:base+at+len(new)]=new; open(V+'on/%s.obj'%a,'wb').write(x)
            try: r=run(a)
            except subprocess.TimeoutExpired: r='NO END'
            put(a,n[:60],'%x'%i.address,i.mnemonic+' '+i.op_str,w,r)
    shutil.copy(p,V+'on/%s.obj'%a)
print(cn)
