# dfn.py OBJ NAMEPART ADDR LEN: disassembly diff of a function of OBJ against Fable.exe
import os,sys,re,difflib
LT=os.environ['LT']; sys.path[:0]=[LT+'/naming_batch',LT+'/coordinator',LT+'/pk_all']; import decl_check as DC, pk_all as P
from capstone import *
o,n,a,l=sys.argv[1:5]; a=int(a,16); md=Cs(CS_ARCH_X86,CS_MODE_32); d=lambda b:[re.sub(r'^(j\w+) .*',r'\1',x.mnemonic+' '+re.sub(r'0x[0-9a-f]{5,}','A',x.op_str)) for x in md.disasm(b,a)]
sc,sy=DC.read(o); K=DC._key(sc); s=sc[[K[k] for k in K if n in str(k[2])][0]]; b=bytes(next(s[k] for k in ('data','raw','bytes') if k in s))
print('\n'.join(difflib.unified_diff(d(bytes(P.rd(a,int(l)))),d(b),'Fable.exe','object',lineterm='',n=5)))
