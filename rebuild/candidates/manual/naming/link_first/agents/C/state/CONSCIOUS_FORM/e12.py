import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/ec')
from e10 import *
SW='#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31\n'
RD='#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA\n'
TON='#pragma optimize("t",on)\n'; TOFF='#pragma optimize("",on)\n'
def g(ck,n,t,late,rd):
    c=C.replace('FABLE_FORCEINLINE',ck); d=p(n)+DD+p(None)
    x=(TON if t else '')+c+d+(TOFF if t else '')
    s=SRC
    if rd: s=s.replace(SW,SW+RD)
    a=s.index(C); b=s.index('void NScript::CPersonalScript_EmptyScript::CLeader::Main()')
    if late: x+='inline CScriptThing::~CScriptThing() {}\n'
    s=s[:a]+x+s[b:]
    if late: s=s.replace(SW,'')
    return s
if __name__=='__main__':
    J=[]
    for n in (1,2,3):
        for t in (0,1):
            for rd in (0,1): J.append(('12_%d_t%d_rd%d'%(n,t,rd),g('FABLE_FORCEINLINE',n,t,0,rd),F0))
    J.append(('12_2_1_late_1',g('inline',2,1,1,1),F0)); J.append(('12_2_0_late_1',g('inline',2,0,1,1),F0))
    rep(J)
