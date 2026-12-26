# class tables whose address one of the kit's functions stores (imm32 after C7 xx), with slots
import sys,os,subprocess,re
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/C_PERSTAB_1/'
sys.argv=['x']; exec(open(R+'tabs.py').read())
from capstone import *
NN={}
for f in ('new_names.tsv','names2.tsv'):
    for l in open(R+f):
        q=l.rstrip().split('\t'); NN[q[0]]=q[1]
import glob
AL=sorted(int(m,16) for m in re.findall(r"Address = '([0-9a-f]{8})'",open(W+'rebuild/build_candidates.ps1',encoding='utf-8-sig').read()))
md=Cs(CS_ARCH_X86,CS_MODE_32); T={}
rows=[a for a in open(R+'in.txt').read().split()]
for a in sorted(set(rows)):
    v=int(a,16); nx=min([x for x in AL if x>v][:1] or [v+1500])
    for i in md.disasm(d[off(v):off(v)+1500],v):
        if i.mnemonic=='mov' and ('ptr [' in i.op_str) and (m:=re.search(r', 0x(12[0-9a-f]{5}|13[0-9a-f]{5})$',i.op_str)):
            t=int(m[1],16)
            if 0x401000<=dw(t)<0x1230000: T.setdefault(t,a)
        if i.address+i.size>=nx: break
for t,a in sorted(T.items()):
    vec='Vector' in rtti(t) or (rtti(t)=='-' and False) or NN.get(a,'').startswith('??$TransferVector')
    print('%08x %s by %s %s'%(t,rtti(t)[:110],a,NN.get(a,'')[:110]))
    for i in range(4 if vec else 2):
        h='%08x'%dw(t+4*i); n=NN.get(h) or leaf(h); print('   ',i,h,'KIT' if h in rows else '   ',n[:260])
