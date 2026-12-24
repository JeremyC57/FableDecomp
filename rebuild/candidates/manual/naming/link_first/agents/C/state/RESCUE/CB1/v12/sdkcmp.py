import sys,subprocess,os,re
from lib import *
L_=os.environ['L']
from capstone import *
md=Cs(CS_ARCH_X86,CS_MODE_32)
for a,s in (('00c35af0','_CODA_SourceSetGain@8'),('00c35b30','_CODA_SourceSetLevelEnvelope@8'),('00c35c30','_CODA_SourceStop@12'),('00c35c50','_CODA_SourceReleaseEnvelopes@12')):
    o=L_+'/v12/sdk.bin'; r=subprocess.run(['python3',L_+'/v12/cs/rel.py',sys.argv[1],s,o],capture_output=True,text=True).stdout; b=open(o,'rb').read(); print('=====',a,r.strip().replace('\n',' ; '))
    f=lambda c,v:[(i.mnemonic+' '+i.op_str) for i in md.disasm(c,v)]
    x=f(b,int(a,16)); y=f(rd(int(a,16),len(b)),int(a,16)); 
    for i in range(max(len(x),len(y))): p=x[i] if i<len(x) else ''; q=y[i] if i<len(y) else ''; print('  %-45s %-45s %s'%(p,q,'' if p==q else '*'))
