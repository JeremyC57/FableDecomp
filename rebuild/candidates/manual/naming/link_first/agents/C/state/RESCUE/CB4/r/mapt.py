import re,subprocess,sys,os,struct
from capstone import *
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB4'; os.chdir(S+'/wt_cb4_t')
SS={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv') if re.match(r'[0-9a-f]{8}\t',l)}
d=open(os.environ['FABLE_EXE'],'rb').read(); e=struct.unpack_from('<I',d,0x3c)[0]; k=struct.unpack_from('<H',d,e+6)[0]; o=e+24+struct.unpack_from('<H',d,e+20)[0]
sec=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(k)]
off=lambda a:next(a-0x400000-va+ro for vs,va,rs,ro in sec if va<=a-0x400000<va+max(vs,rs))
md=Cs(CS_ARCH_X86,CS_MODE_32)
def body(a):
    r=[]
    for x in md.disasm(d[off(a):off(a)+200],a):
        r.append(x)
        if x.mnemonic=='ret': break
    return r
calls=lambda b:['%08x'%int(x.op_str,16) for x in b if x.mnemonic=='call' and x.op_str.startswith('0x')]
rd=lambda v:'%08x'%int(v,16)
for a in [x for x in SS if 'map_T_' in SS[x]]:
    b=body(int(a,16)); t=calls(b)[0]; B=body(int(t,16)); s=calls(B); q=body(int(s[0],16)) if s else []
    sz=[x.op_str for x in q if x.mnemonic=='push' and x.op_str.startswith('0x')]
    print(a,len(b),t,SS.get(t,'UNLANDED')[:60],'|',s[0] if s else '-',SS.get(s[0],'UNLANDED')[:60] if s else '',sz,calls(q))
