// CCreatureAction_ShowToSheatheTrophy::~CCreatureAction_ShowToSheatheTrophy() -- compiler-generated: the class has no member of its own, so this is the implicit destructor of its base expanded: PEmitter (+0xB5), PTrophyBeingShown (+0xA8), then ~CCreatureActionBase by a tail jump
// Leaf: ??1CCreatureAction_ShowToSheatheTrophy@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006DD6C0, 33 bytes: `push esi ; mov esi,ecx ; lea ecx,[esi+0B5h] ; call 0x00A01C10 ; lea ecx,[esi+0A8h] ; call 0x00A01C10 ;
//   mov ecx,esi ; pop esi ; jmp 0x00693EF0`. No call, jump or reference reaches it: a pick-any copy that the linker kept.
// Name: FableWin.pdb has this spelling (object debug/tc_trophy.obj, symbol 44). The proof stands in the row of the base's destructor, 0x006DD690: only two action classes have the pointers
//   at +0xA8 and +0xB5, CCreatureAction_ShowTrophy and CCreatureAction_ShowToSheatheTrophy (RTTI: derived from it; Ego_r.pdb: no member of its own), retail holds their
//   two implicit destructors back to back, and VC7.1 writes the one of the base first.
// Callees: ??1CBaseIntelligentPointer@@UAE@XZ 0x00A01C10 (twice), ??1CCreatureActionBase@@UAE@XZ 0x00693EF0.
// Was the generated stand-in ??1CAggregate_006dd6c0@@QAE@XZ.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object by name, so that VC7.1 emits the implicit destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_SHOWTROPHY_USE
#define FABLE_RETAIL_VT_CCREATUREACTION_SHOWTROPHY
#define FABLE_RETAIL_SHOWTROPHY_IMPLICIT_DTOR_PASS33
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_ShowToSheatheTrophy.h"

namespace {
void EmitCCreatureAction_ShowToSheatheTrophyDestructor(CCreatureAction_ShowToSheatheTrophy* p)
{
    p->CCreatureAction_ShowToSheatheTrophy::~CCreatureAction_ShowToSheatheTrophy();
}
}
