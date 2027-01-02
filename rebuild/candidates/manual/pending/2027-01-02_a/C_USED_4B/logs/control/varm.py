"""varm.py ADDRESS STEP : mistakes planted in the machine code of the row's function and of the object's Transfer(value) copies that its test runs (reloc fields are left out). Every STEP-th place:
a condition turned round, always taken, never taken; an offset or a number 4 higher; another register; a push or a dec left out. The row's test must reject each."""
import os,sys,re,struct,subprocess; a,step=sys.argv[1],int(sys.argv[2]); sys.argv=['x','x','x']; import capstone,mkt,members; from lib7 import funcs; K=mkt.K
ob=K+'o/%s.obj'%('00676be0' if a=='00676ad0' else a); F=funcs(ob); d=open(ob,'rb').read(); syms=subprocess.check_output(['objdump','-t',ob],text=True)
NM=['??1CThingComponentSet@@QAE@XZ'] if a=='00450ba0' else ['??1?$CPersistTraits@VCThingComponentSet@@@@QAE@XZ'] if a=='00676ad0' else [mkt.ONE['E'][1]] if a=='00452045' else ['?TransferBinaryIn@?$CPersistTraits@W4ETutorialCategory@@@@QAEXAAVCMemoryDataInputStream@@AAW4ETutorialCategory@@@Z'] if a=='0040fef0' else [mkt.NAME[a][1]]+[mkt.ONE[k][1] for k in sorted({k for _,k in members.table(a)})]
M=[]; md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); md.detail=True
for nm in NM:
    sel,b,rel=F[nm]; R=set(); [R.update(range(r[0],r[0]+4)) for r in rel]
    sec=int(re.search(r'\(sec\s+([1-9]\d*)\)\(fl 0x[0-9a-f]+\)\(ty\s+20\)\(scl\s+2\)[^\n]* '+re.escape(nm)+r'\n',syms)[1]); i=struct.unpack_from('<I',d,20+40*(sec-1)+20)[0]; assert d[i:i+len(b)]==bytes(b)
    for x in md.disasm(bytes(b),0):
        def put(off,new,why):
            if not set(range(off,off+len(new)))&R: M.append((i,nm[:34],off,new,'%s %s: %s'%(x.mnemonic,x.op_str,why)))
        o=x.address; p=x.bytes
        if 0x70<=p[0]<0x80: put(o,bytes([p[0]^1]),'the condition turned round'); put(o,b'\xeb','always taken'); put(o,b'\x90\x90','never taken')
        if x.disp_size and x.disp_offset: put(o+x.disp_offset,bytes([(p[x.disp_offset]+4)&255]),'offset 4 higher')
        if x.imm_size and x.imm_offset and not x.group(capstone.CS_GRP_JUMP) and not x.group(capstone.CS_GRP_CALL): put(o+x.imm_offset,bytes([p[x.imm_offset]^4]),'number ^4')
        if x.mnemonic in('push','mov') and len(p)==2 and p[0]==0x8b and p[1]>=0xc0: put(o+1,bytes([p[1]^1]),'another register')
        if x.mnemonic in('dec','push') and len(p)<4: put(o,b'\x90'*len(p),'left out')
w=K+'w_'+a; os.makedirs(w,exist_ok=True); M=M[::step]; n=f=0; rows=[]; T,P=mkt.info(a)
for i,nm,off,new,why in M:
    e=bytearray(d); e[i+off:i+off+len(new)]=new; open(w+'/v.obj','wb').write(e)
    r=subprocess.run(['nice','-n','10','python3',os.environ['KEEP']+'/runtest.py',w+'/v.obj',K+'st/rebuild/tests/'+T,P,w],capture_output=True,text=True,env=dict(os.environ,RUN_MAX='6')).stdout.split(); r=r[0] if r else 'FAIL'; n+=1; f+=r!='PASS'
    rows.append('%s\t%s\t%s\t+%x\t%s'%(a,r,nm,off,why)); r=='PASS' and print(rows[-1],flush=True)
print(a,n,'mistakes,',f,'rejected',flush=True); open(K+'v_%s.tsv'%a,'w').write('\n'.join(rows)+'\n')
