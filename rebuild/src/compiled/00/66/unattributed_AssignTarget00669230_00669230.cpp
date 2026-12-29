// CThingDeadCreature::SetKiller(const CThingCreatureBase*) -- routes the argument through a temporary CIntelligentPointer<const CThingCreatureBase> into the member pointer at +0xd8
// Leaf: ?SetKiller@CThingDeadCreature@@QAEXPBVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00669230, oracle length 74 bytes.
// Retail bytes:  sub esp,8 ; push esi ; mov esi,ecx ; lea ecx,[esp+4] ; call CBaseIntelligentPointer::CBaseIntelligentPointer ; mov eax,[esp+10h] ; push eax ; lea ecx,[esp+8] ; mov dword ptr [esp+8],offset CIntelligentPointer<const CThingCreatureBase>::`vftable' ; call SetPItem ; lea ecx,[esp+4] ; call GetPItem ; push eax ; lea ecx,[esi+0xd8] ; call SetPItem ; lea ecx,[esp+4] ; call ~CBaseIntelligentPointer ; pop esi ; add esp,8 ; ret 4
// Shape: `PKiller = pkiller` makes a temporary CIntelligentPointer<const CThingCreatureBase> (class table 0x0125AAEC, SetPItem 0x00A01B90); PKiller (+0xD8)
// takes what GetPItem 0x00A01B50 gives back; the destructor 0x00A01C10 ends the temporary.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGDEADCREATURE_KILLER_PASS26
#define FABLE_RETAIL_CTHINGDEADCREATURE_SETKILLER
#include "fable_string.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingDeadCreature.h"

void CThingDeadCreature::SetKiller(const CThingCreatureBase* pkiller)
{
    PKiller = pkiller;
}
