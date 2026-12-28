# mklt.py: the landed tests of the two guards (lt/) -> et/: what the row's object has now itself goes out of the test, what it asks for new is named
import re
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_ALIVESLOT_1/'
for a in ('00da6d50','00da7830'):
    t=open(R+'lt/%s.cpp'%a).read()
    for d in (r'bool CScriptThing::IsDead\(\) const STUBR\(0\)\n',r'CScriptThing::CScriptThing\(const CScriptThing& other\) : .*\n'):   # IsAlive stays a trap in 00da6d50
    #r'bool CScriptThing::IsAlive\(\) const STUBR\(0\)\n',r'bool CScriptThing::IsDead\(\) const STUBR\(0\)\n',r'CScriptThing::CScriptThing\(const CScriptThing& other\) : .*\n'):
        t,n=re.subn('(?m)^'+d,'',t); assert n==1 or 'IsAlive' in d,(a,d,n)
    k='#pragma comment(linker, "/alternatename:?v00@CPredicateBase@NScript@@UAEXXZ=_VirtualTrap")\n'; assert t.count(k)==1
    t=t.replace(k,''.join('#pragma comment(linker, "/alternatename:%s=_VirtualTrap")\n'%s for s in ('??RCIsThingAlive@NScript@@UBE_NXZ','?Clone@CIsThingAlive@NScript@@UBEPAVCPredicateBase@2@XZ')))
    open(R+'et/%s.cpp'%a,'w').write(t)
