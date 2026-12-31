"""cmpdis.py OBJ ROW HOME... : the copy in OBJ (by the function name of the pair HOME/ROW in $L/used_copies.tsv) beside Fable.exe at the home"""
import os,sys
sys.path.insert(0,os.environ['KEEP']); import trycure as T, samebytes as SB; from capstone import *
md=Cs(CS_ARCH_X86,CS_MODE_32); obj,row=sys.argv[1:3]
def ls(b,a,rl=()):
    o=[]; R=dict((x[0],x[2]) for x in rl)
    for i in md.disasm(bytes(b),a):
        t='%s %s'%(i.mnemonic,i.op_str)
        for k in range(i.address,i.address+i.size):
            if k in R: t+=' <'+R[k][:40]+'>'
        o.append(t)
        if i.mnemonic in('ret','int3') and not rl: break
    return o
for h in sys.argv[3:]:
    f=next((q[1] for q in T.P[row] if q[0]==h),None) or SB.leaf(int(h,16)) or T.SELF.get(h,'?'); r=T.fn(obj,f); print('==',h,f[:90]); 
    if r: print('  copy:',' ; '.join(ls(r[0],0,r[1])))
    print('  home:',' ; '.join(ls(SB.im[int(h,16)-0x400000:int(h,16)-0x400000+len(r[0] if r else b' '*80)+40],0)))
