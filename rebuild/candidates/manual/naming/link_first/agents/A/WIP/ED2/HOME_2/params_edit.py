"""params_edit.py : 0x006A5D90 takes CTCParamsPhysicsBase's constructor from the shared header (opt-in CTOR_BODY, pick-any and out of line) instead of defining it strongly; 0x00835FD0 defines it inline (pick-any)"""
import glob
def ed(a,L):
    p=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; b=open(p,'rb').read(); crlf=b'\r\n' in b; t=b.decode('latin-1').replace('\r\n','\n')
    for old,new in L: assert t.count(old)==1,(a,old,t.count(old)); t=t.replace(old,new)
    open(p,'wb').write((t.replace('\n','\r\n') if crlf else t).encode('latin-1')); print(p)
ed('006a5d90',[('#include "engine/CTCParamsPhysicsBase.h"\n\nCTCParamsPhysicsBase::CTCParamsPhysicsBase(const C3DVector& position, const CRightHandedSet& rhs)\n    : Position(position), Rhs(rhs)\n{\n}\n','#define FABLE_RETAIL_CTCPARAMSPHYSICSBASE_CTOR_BODY   // the constructor 0x006A06E0 is a pick-any function, called here\n#include "engine/CTCParamsPhysicsBase.h"\n')])
ed('00835fd0',[('\nCTCParamsPhysicsBase::CTCParamsPhysicsBase(const C3DVector&p,','\ninline CTCParamsPhysicsBase::CTCParamsPhysicsBase(const C3DVector&p,')])   # its CRightHandedSet is local, so the header does not fit yet
