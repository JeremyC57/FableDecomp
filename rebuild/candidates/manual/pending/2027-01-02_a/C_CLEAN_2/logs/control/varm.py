"""varm.py ADDRESS STEP : mistakes planted in the machine code of a function inside the unit's object (most of it is written by the compiler, there is no text to change). Every STEP-th place:
a condition turned round, a jump always taken, an offset or a number 4 (1 for bytes) higher, another register given. The row's test must reject each."""
import os,sys,re,subprocess; a,step=sys.argv[1],int(sys.argv[2]); sys.argv=['x','x','x']; import capstone; from lib7 import funcs; import mkt; K=mkt.K
NM={'00443e20':'??1CSubtitleRenderer@@UAE@XZ','0043a570':'??1CPlayerGui@@UAE@XZ','00444f20':'??_GCPlayerGui@@UAEPAXI@Z','004405d0':mkt.B%(mkt.ST,mkt.ST),'00440650':mkt.B%(mkt.SM,mkt.SM),'00440cb0':mkt.LI%(mkt.ST,mkt.ST),'00440d40':mkt.LI%(mkt.SM,mkt.SM)}
sel,b,rel=funcs(K+'o/new.obj')[NM[a]]; R=set()
for r in rel: R.update(range(r[0],r[0]+4))
d=open(K+'o/new.obj','rb').read(); syms=subprocess.check_output(['objdump','-t',K+'o/new.obj'],text=True); sec=int(re.search(r'\(sec\s+([1-9]\d*)\)\(fl 0x[0-9a-f]+\)\(ty\s+20\)\(scl\s+2\)[^\n]* '+re.escape(NM[a])+r'\n',syms)[1])
import struct; i=struct.unpack_from('<I',d,20+40*(sec-1)+20)[0]; assert d[i:i+len(b)]==bytes(b)
M=[]; md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); md.detail=True
for x in md.disasm(bytes(b),0):
    def put(off,new,why):
        if not set(range(off,off+len(new)))&R: M.append((off,new,'%s %s: %s'%(x.mnemonic,x.op_str,why)))
    o=x.address; p=x.bytes
    if 0x70<=p[0]<0x80: put(o,bytes([p[0]^1]),'the condition turned round'); put(o,b'\xeb','always taken'); put(o,b'\x90\x90','never taken')
    if x.disp_size and x.disp_offset: put(o+x.disp_offset,bytes([(p[x.disp_offset]+4)&255]),'offset 4 higher')
    if x.imm_size and x.imm_offset and not x.group(capstone.CS_GRP_JUMP) and not x.group(capstone.CS_GRP_CALL): put(o+x.imm_offset,bytes([p[x.imm_offset]^4]),'number ^4')
    if x.mnemonic in('push','mov') and len(p)==2 and p[0]==0x8b and p[1]>=0xc0: put(o+1,bytes([p[1]^1]),'another register')
    if x.mnemonic=='dec': put(o,b'\x90'*len(p),'left out')
os.makedirs(K+'w_'+a,exist_ok=True); M=M[::step]; n=f=0; rows=[]
for off,new,why in M:
    e=bytearray(d); e[i+off:i+off+len(new)]=new; open(K+'w_'+a+'/v.obj','wb').write(e); T,P=mkt.info(a)
    r=subprocess.run(['python3',os.environ['KEEP']+'/runtest.py',K+'w_'+a+'/v.obj',K+'st/rebuild/tests/'+T,P,K+'w_'+a],capture_output=True,text=True,env=dict(os.environ,RUN_MAX='6')).stdout.split(); r=r[0] if r else 'FAIL'; n+=1; f+=r!='PASS'
    rows.append('%s\t%s\t+%x\t%s'%(a,r,off,why)); r=='PASS' and print(rows[-1],flush=True)
print(a,n,'mistakes,',f,'rejected'); open(K+'v_%s.tsv'%a,'w').write('\n'.join(rows)+'\n')
