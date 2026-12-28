import re
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; R=L+'r/C_ALIVESLOT_1/'; W=S+'wt_cb2_h/'
F={re.search(r'_([0-9a-f]{8})\.cpp',l)[1]:l.strip() for l in open(L+'r/files.txt') if re.search(r'_([0-9a-f]{8})\.cpp',l)}
rd=lambda a:open(W+F[a],encoding='latin-1',newline='').read().replace('\r\n','\n')
H='''#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CSPAWNEDFUNC1_CALL_PROCESS_PASS33
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CRGBColour.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CSpawnedFunc1.h"
#include "engine/fable_script_def_global.h"
#include "engine/CIsThingAlive.h"
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
#define FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29
#include "engine/CQ_MinionClifftopChaseScript.h"
#undef FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29
'''
def cls(n,flag): return '''namespace NScript {
class CQ_MinionClifftopChaseScript::%s : public CEntityScriptBase {
public:
    virtual CScriptBase* GetParentScript() const;
protected:
    CQ_MinionClifftopChaseScript& ParentClass;   // +0x14
    CQ_SunnyvaleMasterData* PMasterData;   // +0x18
private:
    bool %s;   // +0x1c
    long HealthBarID;   // +0x20
    virtual void Main();
};
}
'''%(n,flag)
for a,n,fl,dist in (('00da6d50','CBalverineFightingGuard','ExplainedAboutSummoning','IsDistanceBetweenThingsUnder'),('00da7830','CCorneredGuard','AskedForHerosHelp','IsDistanceBetweenThingsOver')):
    t=rd(a); hd=t[:re.search(r'(?m)^(?!//)',t).start()]; b=t[t.index('void NScript::CQ_MinionClifftopChaseScript::%s::Main()'%n):]
    b=b.replace('reinterpret_cast<const CScriptThingView&>(attacker).Thing().IsAlive()','attacker.IsAlive()').replace('ParentClass->','ParentClass.').replace(' 0, ParentClass, &CQ',' 0, &ParentClass, &CQ')
    d='bool FABLE_FASTCALL %s(const CScriptThing& a, const CScriptThing& b, float distance);\n'%dist
    open(R+'v/%s.cpp'%a[-4:],'w',encoding='latin-1').write(hd+H+d+cls(n,fl)+'\n'+b)
