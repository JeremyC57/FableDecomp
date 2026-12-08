// CThingAICreature::SetSpouseCreature(CThingAICreature*) -- assigns the SpouseCreature intelligent pointer from a CIntelligentPointer<CThingAICreature> temporary
// Leaf: ?SetSpouseCreature@CThingAICreature@@QAEXPAV1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00512350, 74 bytes, thiscall `ret 4` (out-of-line COMDAT of the inline member).
// NFB11 run b12a12 (acctB_b12a12): name from Ego_r.pdb + FableWin.pdb (?AssignTarget_00512350@CClass_00512350... was a made-up AssignTarget class); B's 0x00502E90 already
//   binds this spelling. The body is engine/CThingAICreature.h's FABLE_RETAIL_CTHINGAICREATURE_RELATIONS inline member (B's opt-in);
//   retail keeps this out-of-line copy for the call sites it does not expand, so one member-pointer use makes VC7.1 emit it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_CTHINGAICREATURE_WORKBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_RELATIONS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGBUILDING
#include "fable_string.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBuilding.h"

#ifdef _MSC_VER
// As the landed 0x006C6990: the 18-byte CThingAICreature pointer constructor at 004d67e3 owns the 28-byte deleting destructor
// ??_G?$CIntelligentPointer@VCThingAICreature@@@@UAEPAXI@Z at 004d6931 (vftable witness); both use the size profile, so the
// default constructor is instantiated under optimize("s") before the setter first needs the vftable.
#pragma optimize("s",on)
#endif
template<> inline CIntelligentPointer<CThingAICreature>::CIntelligentPointer() {}
template CIntelligentPointer<CThingAICreature>::CIntelligentPointer();
#ifdef _MSC_VER
#pragma optimize("t",on)
#endif
// Emission helper: takes the member's address so the inline body is emitted out of line.
void (CThingAICreature::*g_SetSpouseCreature)(CThingAICreature*) = &CThingAICreature::SetSpouseCreature;
