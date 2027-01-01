"""var5.py : wrong variants for C_USED_5 -> w/F5/var.tsv. (1) the machine code of the cured path in each row's object (DeleteData of CAction; the view cone test): every jump turned, every number changed, every store or call left out;
(2) the source of ~CAction 0x0053FD00 that the tests include, changed"""
import sys,os,shutil,re; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *; import capstone; from capstone import x86
N=S+'/lanes/ED2/n1/'; V=N+'w/F5/va/'; shutil.rmtree(V,ignore_errors=True); shutil.copytree(N+'w/F5/st',V); md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); md.detail=True; out=open(N+'w/F5/var.tsv','w'); cn=collections.Counter()
def run(a):
    e=dict(os.environ,KEEP=S+'/keep/ED7',FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1],W=W[:-1]); r=subprocess.run(['python3','-B',S+'/keep/ED6/U3/tests/tt7.py',V[:-1],a],capture_output=True,text=True,env=e,stdin=subprocess.DEVNULL,timeout=300).stdout; return re.search(r'^   (\w+)',r,re.M)[1] if re.search(r'^   (\w+)',r,re.M) else '?'
def put(*x): cn[x[-1]]+=1; out.write('\t'.join(x)+'\n'); out.flush()
DD='?DeleteData@?$CCountedPointer@VCAction@NUISystem@@@@SIXPAX@Z'; FV='??RCThingFilter_IsInFOV@@QBE_NABVC3DVector@@@Z'
for a,f in(('0059d270',DD),('0059ed42',DD),('0059fee3',DD),('005eeff2',DD),('00803d60',FV)):
    p=N+'w/F5/o/%s.obj'%a; b=open(p,'rb').read(); o=Ob(p); q=[f]; 
    if f==DD: q+=[n for n in o.fn if n=='??_GCAction@NUISystem@@QAEPAXI@Z' and o.fn[n][0] in o.reach(f)]
    for n in q:
        d,R,sc,v=o.code(n); k=20+40*(sc-1); base=struct.unpack_from('<I',b,k+20)[0]+v; rel={x for p_,_,_ in R for x in range(p_,p_+4)}; M=[]
        for i in md.disasm(d,0):
            z=range(i.address,i.address+i.size); esp=i.operands and i.operands[0].type==x86.X86_OP_REG and i.reg_name(i.operands[0].reg)=='esp'
            if i.bytes[0]&0xf0==0x70: M.append((i,'jump turned round',i.address,bytes([i.bytes[0]^1])))
            elif i.bytes[0]==0x0f and i.bytes[1]&0xf0==0x80: M.append((i,'jump turned round',i.address+1,bytes([i.bytes[1]^1])))
            elif i.mnemonic=='call': M.append((i,'call left out',i.address,(b'\x83\xc4\x04' if 0 else b'')+b'\x90'*i.size))
            elif i.imm_offset and not esp and i.mnemonic!='ret' and i.address+i.imm_offset not in rel: M.append((i,'number changed by 1',i.address+i.imm_offset,bytes([i.bytes[i.imm_offset]^1])))
            elif i.disp_offset and i.address+i.disp_offset not in rel: M.append((i,'place 4 further',i.address+i.disp_offset,bytes([(i.bytes[i.disp_offset]+4)&255])))
            elif i.mnemonic in('fadd','faddp','fsubr','fxch'): M.append((i,'instruction left out',i.address,b'\x90'*i.size))
        for i,w,at,new in M:
            x=bytearray(b); x[base+at:base+at+len(new)]=new; open(V+'on/%s.obj'%a,'wb').write(x)
            try: r=run(a)
            except subprocess.TimeoutExpired: r='NO END'
            put(a,n[:60],'%x'%i.address,i.mnemonic+' '+i.op_str,w,r)
    shutil.copy(p,V+'on/%s.obj'%a)
s=open(W+'rebuild/src/compiled/00/53/CAction_CAction_0053fd00.cpp',encoding='latin1').read(); t=V+'rebuild/src/compiled/00/53/CAction_CAction_0053fd00.cpp'; os.makedirs(os.path.dirname(t)); c='(*it)->ActionParamType != UI_ACTION_PARAM_TYPE_COMPONENT'; l='it != UIActionParams.end(); ++it'; assert s.count(c)==s.count(l)==1
for w,z in(('unchanged',s),('only COMPONENT deleted',s.replace(c,c.replace('!=','=='))),('all deleted',s.replace(c,'true')),('none deleted',s.replace(c,'false')),('NONE kept, not COMPONENT',s.replace(c,'(*it)->ActionParamType != 0')),('only the first',s.replace('            delete *it;','            { delete *it; break; }')),('the first left out',s.replace('it = UIActionParams.begin();','it = ++UIActionParams.begin();'))):
    open(t,'w',encoding='latin1').write(z); put('0059fee3','~CAction 0053fd00 (source)','-','-',w,run('0059fee3'))
print(cn)
