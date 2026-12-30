"""ctlf.py: every fstp / fst / fistp store of the own function: the value is dropped (fstp st(0)) or, for fst, nothing happens -> ctlf.log"""
import sys,re,subprocess
sys.argv=['x']
import ctl
from ctl import *
o=open('ctlf.log','w')
for l in open('ctl.log'):
    r=l[:8]
    x,mp,inc=exe(r);b=x.read_bytes();a,e=place(r,mp,inc);of=off(b,a);y=x.with_suffix('.c.exe');cs=Cs(CS_ARCH_X86,CS_MODE_32);cs.detail=True;n=k=0;miss=[]
    for z in cs.disasm(b[of:of+e-a],a):
        if z.mnemonic not in('fstp','fst','fistp','fist') or z.operands[0].type!=X86_OP_MEM:continue
        d=bytearray(b);i=of+z.address-a;d[i:i+z.size]=(b'\xdd\xd8' if z.mnemonic[-1]=='p' else b'')+b'\x90'*(z.size-(2 if z.mnemonic[-1]=='p' else 0));y.write_bytes(d);n+=1
        try:q=subprocess.run([V.WINE,str(y)],capture_output=True,text=True,errors='replace',env=E,timeout=8);g=q.returncode==0 and 'FAIL' not in q.stdout and bool(re.search(tg.pat(r),q.stdout))
        except subprocess.TimeoutExpired:g=False
        if g:miss.append('+%x store %s %s'%(z.address-a,z.mnemonic,z.op_str))
        else:k+=1
    if n:o.write('%s float stores %d noticed %d | not noticed: %s\n'%(r,n,k,miss or 'none'));o.flush()
o.write('CTLFDONE\n');o.flush()
