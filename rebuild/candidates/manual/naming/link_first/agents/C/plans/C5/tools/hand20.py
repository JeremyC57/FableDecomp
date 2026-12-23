"""hand20.py: 20 random renames of tmp/RENAMES.tsv for the check by hand: the retail dword of the slot read afresh, the row's title and retail lines, disassembly start."""
import csv,random,struct,os,glob,re
from capstone import *
W=os.environ['FABLE_ROOT']; E=open(os.environ['FABLE_EXE'],'rb').read(); e=struct.unpack_from('<I',E,0x3c)[0]; n=struct.unpack_from('<H',E,e+6)[0]; o=e+24+struct.unpack_from('<H',E,e+20)[0]
sec=[struct.unpack_from('<8sIIII',E,o+40*i) for i in range(n)]
off=lambda va: next(s[4]+va-0x400000-s[2] for s in sec if s[2]<=va-0x400000<s[2]+max(s[1],s[3]))
S={ (r['table'],r['fn']):r for r in csv.DictReader(open('tmp/SLOTTAB.tsv'),delimiter='\t')}; L=[r for r in csv.DictReader(open('tmp/RENAMES.tsv'),delimiter='\t')]; random.seed(20); md=Cs(CS_ARCH_X86,CS_MODE_32)
for r in random.sample(L,20):
    t=r['tables'].split()[0]; s=S[t,r['address']]; q=struct.unpack_from('<I',E,off(int(s['retail'],16)+4*int(s['slot'])))[0]
    f=glob.glob(W+'/rebuild/src/compiled/%s/%s/*_%s.cpp'%(r['address'][:2],r['address'][2:4],r['address'])); T=[l for l in open(f[0],errors='replace').read().split('\n') if l.startswith('//') and 'Leaf' not in l and 'Name' not in l and 'Plan ph' not in l][:1] or ['-'] if f else ['-']
    print(t[4:],'slot',s['slot'],'%08x'%q,'EQUAL' if q==int(r['address'],16) else 'NOT','\n  old',r['old'][:110],'\n  new',r['new'][:150],'\n ',T[0][:230],'\n  ',' ; '.join(i.mnemonic+' '+i.op_str for i in list(md.disasm(E[off(q):off(q)+40],q))[:7]))
