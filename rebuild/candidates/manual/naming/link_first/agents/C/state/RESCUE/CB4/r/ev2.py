import re
exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r/ev1.py').read().split("\nBASE='''")[0]); BASE=''
def rd(a): return open(SRC[a]).read()
def wr(a,t): open(f'{I}/src/{a}.cpp','w').write(t)
def sub(t,a,b,n=1):
    assert t.count(a)==n,(a,t.count(a)); return t.replace(a,b)
def cut(t,a,b,new):
    i=t.index(a); j=t.index(b,i)+len(b); return t[:i]+new+t[j:]
P='#define FABLE_RETAIL_CINTELLIGENTPOINTER\n'
T='#define FABLE_RETAIL_CCLASS\n#define FABLE_RETAIL_BASE_OBJECT\n#include "engine/CBaseObject.h"\n#include "engine/CThing.h"\nclass CBaseObjectPointer;\n'
def head(t): return ''.join(l+'\n' for l in t.split('\n') if l.startswith('//') and not l.startswith('// Naming (N3'))
# ReceivedMoney, HitThing constructors on their headers
t=rd('0084ae00'); wr('0084ae00',t[:t.index('struct __declspec')]+T+P+'''#include "engine/NEntityEvents_CEventReceivedMoney.h"

NEntityEvents::CEventReceivedMoney::CEventReceivedMoney(CThing& giver, long amount)
    : ThingGivingItem(&giver), Amount(amount)
{
}
''')
t=rd('008110a0'); wr('008110a0',t[:t.index('struct __declspec')]+T+P+'''#define FABLE_RETAIL_CEVENTHITTHING_CANONICAL_BASE
#include "engine/NEntityEvents_CEventHitThing.h"

// Ego_r + FableWin ??0CEventHitThing@NEntityEvents@@QAE@ABVCThing@@AAV2@_N22PBV2@22@Z; the first and the sixth argument are not used.
NEntityEvents::CEventHitThing::CEventHitThing(const CThing&, CThing& thing, bool hit_enemy, bool used_melee_weapon, bool used_ranged_weapon,
    const CThing*, bool flourish, bool decapitate)
    : PThingHit(&thing), HitEnemy(hit_enemy), UsedMeleeWeapon(used_melee_weapon), UsedRangedWeapon(used_ranged_weapon), Flourish(flourish),
      Decapitate(decapitate)
{
}
''')
# UseObject::PerformAction with the constructor of its event in one unit
t=rd('0069fe60')
t=cut(t,'namespace NEntityEvents {\nclass __declspec(novtable) CEventBase','CEventItemUsed(CThing* user) : User(user) {}\n};\n}\n','''#define FABLE_RETAIL_CEVENTTRIGGERED_CANONICAL_BASE
#include "engine/NEntityEvents_CEventTriggered.h"
// The constructor 0x006A0750 is a function of this unit: PerformAction has it expanded, and the linker keeps the one definition.
NEntityEvents::CEventItemUsed::CEventItemUsed(CThing& thing)
    : UsedBy(&thing)
{
}
''')
t=sub(t,'CEventItemUsed(((CThing*)PCreature.GetPItem()))','CEventItemUsed(*((CThing*)PCreature.GetPItem()))'); wr('0069fe60',t)
wr('006a0750',head(rd('006a0750')).replace('// Model: local -- the generated engine headers flatten the vptr into a word, which cannot carry these vtables.\n','')+'#include "../src/compiled/00/69/CCreatureActionUseObject_PerformAction_0069fe60.cpp"\n')
t=rd('008448e0')
t=cut(t,'struct CIntelligentThingPointer','};\n','')
t=cut(t,'namespace NEntityEvents {\nclass __declspec(novtable) CEventBase','CEventOpenedChest(CThing* chest) : Chest(chest) {}\n};\n}\n','''#include "engine/NEntityEvents_CEventOpenedChest.h"
// The constructor 0x0084B080 is a function of this unit: PerformAction has it expanded, and the linker keeps the one definition.
NEntityEvents::CEventOpenedChest::CEventOpenedChest(CThing& chest)
    : PChest(&chest)
{
}
''')
t=sub(t,'CEventOpenedChest(((CThing*)PChest.GetPItem()))','CEventOpenedChest(*((CThing*)PChest.GetPItem()))'); wr('008448e0',t)
wr('0084b080',re.sub(r'// Model: local.*\n(//   .*\n)*','',head(rd('0084b080')))+'#include "../src/compiled/00/84/CCreatureActionOpenChest_PerformAction_008448e0.cpp"\n')
# FrameUpdate
t=rd('00694020')
t=cut(t,'namespace NEntityEvents {\nclass CEventBase { public: CEventBase() : Unknown(0)','    virtual void v00();\n};\n}\n','#include "engine/NEntityEvents_CEventCutSceneAnimEvent.h"\n'); wr('00694020',t)
t=rd('0087f3a0'); t=sub(t,'#include "engine/NEntityEvents_CEventKicked.h"\n','#define FABLE_RETAIL_CEVENTKICKED_CANONICAL_BASE\n#include "engine/NEntityEvents_CEventKicked.h"\n'); wr('0087f3a0',t)
