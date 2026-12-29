// CTCNymph::MakeSummonedCreaturesImmuneToTrap(CTCTrapBase* trap) -- make every live summoned creature immune to the given trap
// Leaf: ?MakeSummonedCreaturesImmuneToTrap@CTCNymph@@SIXPAVCTCTrapBase@@@Z
// Retail: Fable.exe @ 0x0080F240, 46 bytes (+2 int3), static `__fastcall` (trap in ecx -> ebx), plain `ret`.
// Name: FableWin.pdb / Ego_r.pdb `?MakeSummonedCreaturesImmuneToTrap@CTCNymph@@SIXPAVCTCTrapBase@@@Z`; caller 0x007BDCD2.
// Callees: CTCAISummon::GetAllSummonedCreatures() 0x007FDEB0 (static __fastcall, FableWin.pdb: returns
//   list<CIntelligentPointer<CThing> >&), CBaseIntelligentPointer::GetPItem 0x00A01B50, CTCTrapBase::SetThingAsImmune(
//   CThing&) 0x0078839A.
// Shape: STLport list walk (the 4-byte list holds the sentinel node pointer; node: next +0, prev +4, value +8) -- the end
//   node is re-read from the list every pass (`cmp esi,[edi]`), the item passed by reference through `**it`.
// Classes: the shared headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCTRAPBASE
#define FABLE_RETAIL_CTCNYMPH_SUMMONED_IMMUNE_TO_TRAP
#define FABLE_RETAIL_NYMPH_ATTACK_PASS27
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CSUMMONDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CTCAISUMMON_GETALLSUMMONEDCREATURES_DECL
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CNymphDef.h"
#include "engine/CTCAISummon.h"
#include "engine/CTCNymph.h"
#include "engine/CTCTrapBase.h"
#include "stlport/fable_containers.h"
void __fastcall CTCNymph::MakeSummonedCreaturesImmuneToTrap(CTCTrapBase* trap)
{
    std::list<CIntelligentPointer<CThing> >& creatures = CTCAISummon::GetAllSummonedCreatures();
    for (std::list<CIntelligentPointer<CThing> >::iterator it = creatures.begin(); it != creatures.end(); ++it)
        trap->SetThingAsImmune(**it);
}
