// NCreatureMode::CModeJackOfBladesFlash::SetTarget(CThingCreatureBase& target) -- store the target in PTarget (+0x80) through a temporary
//   CIntelligentPointer<CThingCreatureBase> (converting constructor, then the pointer assignment)
// Leaf: ?SetTarget@CModeJackOfBladesFlash@NCreatureMode@@QAEXAAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D7320, 74 bytes, thiscall, `ret 4`.
// Retail bytes:  sub esp,8 ; push esi ; mov esi,ecx ; lea ecx,[esp+4] ; call CBaseIntelligentPointer::CBaseIntelligentPointer ; mov eax,[esp+10h] ; push eax ;
//   lea ecx,[esp+8] ; mov dword ptr [esp+8],offset CIntelligentPointer<CThingCreatureBase>::`vftable' ; call SetPItem ; lea ecx,[esp+4] ; call GetPItem ;
//   push eax ; lea ecx,[esi+80h] ; call SetPItem ; lea ecx,[esp+4] ; call ~CBaseIntelligentPointer ; pop esi ; add esp,8 ; ret 4
// Identity: Ego_r.pdb 0x00818690 + FableWin.pdb 0x02849750 ?SetTarget@CModeJackOfBladesFlash@NCreatureMode@@QAEXAAVCThingCreatureBase@@@Z (public);
//   Ego_r.pdb CModeJackOfBladesFlash has PTarget (CIntelligentPointer<CThingCreatureBase>) at +0x80, the member this stores; the temporary's vtable
//   0x0123E7D8 is RTTI .?AV?$CIntelligentPointer@VCThingCreatureBase@@@@. Sole caller: CCreatureAction_JackFlash::FinishAction 0x008C0C00, right after
//   it builds the mode (ctor 0x008D7E60). The catalog label "CVillageTaskCarryCrate::AssignCreatureToTask" is propagated.
// Respell (agent BEH65, run uJF): was the made-up ?AssignTarget_008d7320@CClass_008d7320@@QAEXPAVCBaseObject@@@Z on row-local pointer models; now the
//   shared engine/NCreatureMode_CModeJackOfBladesFlash.h (opt-in FABLE_RETAIL_CMODEJACKOFBLADESFLASH_UNIT) and engine/CIntelligentPointer.h, the landed
//   CTCBoastingPosition::SetBoastingPodium 0x008147D0 form (`PX = &x;`, the same bytes but for the member offset).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEJACKOFBLADESFLASH_UNIT
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32   // 0x004D6915 as in Fable.exe
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/CModeStandBase.h"
#include "engine/NCreatureMode_CModeJackOfBladesFlash.h"
namespace NCreatureMode {
void CModeJackOfBladesFlash::SetTarget(CThingCreatureBase& target)
{
    PTarget = &target;
}
}
