// CTCBoastingPodium::OnCreate() -- fetch the CBoastingPodiumDef from the parent thing's base def into PDef
// Leaf: ?OnCreate@CTCBoastingPodium@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00813B70.
// Retail bytes:  lea eax, [ecx + 0x28] ; mov ecx, dword ptr [ecx + 4] ; mov ecx, dword ptr [ecx + 0x70] ; push eax ; call 0x8148c0 ; ret 
// Callee: CDefClassBase::GetSubDef<CBoastingPodiumDef> @ 0x008148C0 (Ego_r / FableWin ??$GetSubDef@VCBoastingPodiumDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCBoastingPodiumDef@@@@@Z), on the parent thing's base def
//   (CThing::PeekBaseDef, inline: `*PBaseDef`, the +0x70 word).
// Name fix (PLAN3 S2_SPLIT26S): the self is Ego_r.pdb / FableWin.pdb ?OnCreate@CTCBoastingPodium@@UAEXXZ (release tc_boasting_podium.obj, 19 bytes in Ego_r), the CTCBase slot-4 override
//   (??_7CTCBoastingPodium@@6B@ 0x0124346C slot 4 = 0x00813B70, rtti-vtables-full.tsv; Ego_r CTCBoastingPodium::PDef +0x2C in Ego_r, retail +0x28, CDefPointer<CBoastingPodiumDef const>); was ?OnCreate@CTCBoastingPodium@@QAEXXZ.
//   The class is the shared engine/CTCBoastingPodium.h (opt-ins FABLE_RETAIL_CTCBOASTINGPODIUM_ONCREATE); the generated local tiny-body model is gone.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTCBOASTINGPODIUM_ONCREATE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCBoastingPodium.h"

void CTCBoastingPodium::OnCreate()
{
    ParentThing->PeekBaseDef().GetSubDef(&PDef);
}
