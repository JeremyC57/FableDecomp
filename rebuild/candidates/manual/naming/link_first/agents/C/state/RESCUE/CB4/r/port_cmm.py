import re
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; O=L+'r/R2P1.orig/'; D=L+'in/C_R2PLAIN_1/src/'
INC='''#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#include "engine/CTCCreatureModeManager.h"
'''
def block(t,h):
    i=t.index(h); k=t.index('{',i); d=0
    for j in range(k,len(t)):
        d+=(t[j]=='{')-(t[j]=='}')
        if d==0: break
    e=t.index('\n',j)+1
    return i,e
def port(r,subs=()):
    t=open(O+r+'.cpp').read(); i,e=block(t,'class CTCCreatureModeManager {'); t=t[:i]+INC+t[e:]
    t=re.sub(r'enum ETCInterfaceType \{ \};.*','#include "engine/ETCInterfaceType.h"',t)
    for a,b in subs:
        assert a in t,(r,a); t=t.replace(a,b)
    open(D+r+'.cpp','w').write(t)
P=('ParentThing->','ParentThing.')
CR=('CThingCreatureBase* creature = ParentThing;','CThingCreatureBase* creature = static_cast<CThingCreatureBase*>(&ParentThing);')
FWD=lambda x:(x,x+' : public CThing')
port('008d88a0',[P]); port('008d9350',[P]); port('008da610',[P]); port('008e10e0',[P]); port('008e0990',[P])
DR=[('CThingCreatureBase* owner = Owner;','CThingCreatureBase* owner = static_cast<CThingCreatureBase*>(&ParentThing);'),('    CBaseIntelligentPointer PTarget;','    unsigned char           _pad1c[0x58];\n    CBaseIntelligentPointer PTarget;')]
port('008db460',DR+[('Owner->IsPerformingAnyAction','static_cast<CThingCreatureBase&>(ParentThing).IsPerformingAnyAction'),('CThing* me = Owner;','CThing* me = &ParentThing;'),('Owner->','ParentThing.')])
port('008db240',DR+[('Owner->','ParentThing.')])
CTH='#define FABLE_RETAIL_CTHING_GETTC_EXPANDED\n#include "engine/CThing.h"\n'
port('008e0730',[CR,('class CThingCreatureBase { public:\n',CTH+'class CThingCreatureBase : public CThing { public:\n')])
o=open(O+'008dffd0.cpp').read(); a,b=block(o,'class CThingCreatureBase {')
port('008dffd0',[(o[a:b],'class CThingCreatureBase : public CThing { public:\n    bool SetCurrentAction(const CCreatureActionBase& action);   // 0x006644F0\n};\n'),('ParentThing->GetInterface(&boss, 0xad)','ParentThing.GetTC(TCI_BOSS, &boss)'),CR,('#include "engine/ETCInterfaceType.h"','#include "engine/ETCInterfaceType.h"\n'+CTH[:-1])])
port('008e07f0',[CR,('ParentThing->GetPos','ParentThing.GetPos'),('ParentThing->PPhysics','static_cast<CThingCreatureBase&>(ParentThing).PPhysics')])
port('008d9410',[('m_pThing->','ParentThing.')])
port('008e1670',[('    unsigned char             _pad04[0x80];','    unsigned char             _pad1c[0x68];')])
port('008d6620',[('    virtual long  GetOutOfActionRecoveryFrames();','    unsigned char       _body1c[0x4c];             // +0x1c .. +0x67 mode state\n    virtual void v12();\n    virtual long  GetOutOfActionRecoveryFrames();')])
