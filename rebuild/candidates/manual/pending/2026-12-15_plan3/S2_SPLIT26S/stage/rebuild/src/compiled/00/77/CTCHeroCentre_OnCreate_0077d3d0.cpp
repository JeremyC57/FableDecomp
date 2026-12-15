// CTCHeroCentre::OnCreate() -- fetch the CHeroCentreDef from the parent thing's base def into PDef
// Leaf: ?OnCreate@CTCHeroCentre@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0077D3D0.
// Retail bytes:  lea eax, [ecx + 0xc] ; mov ecx, dword ptr [ecx + 4] ; mov ecx, dword ptr [ecx + 0x70] ; push eax ; call 0x77e430 ; ret 
// Callee: CDefClassBase::GetSubDef<CHeroCentreDef> @ 0x0077E430 (Ego_r / FableWin ??$GetSubDef@VCHeroCentreDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCHeroCentreDef@@@@@Z), on the parent thing's base def
//   (CThing::PeekBaseDef, inline: `*PBaseDef`, the +0x70 word).
// Name fix (PLAN3 S2_SPLIT26S): the self is Ego_r.pdb / FableWin.pdb ?OnCreate@CTCHeroCentre@@UAEXXZ (release tc_hero_centre.obj, 19 bytes in Ego_r), the CTCBase slot-4 override
//   (??_7CTCHeroCentre@@6B@ 0x0126AF94 slot 4 = 0x0077D3D0, rtti-vtables-full.tsv; Ego_r CTCHeroCentre::PDef +0x0C, CDefPointer<CHeroCentreDef const>); was ?OnCreate@CTCHeroCentre@@QAEXXZ.
//   The class is the shared engine/CTCHeroCentre.h (opt-ins FABLE_RETAIL_CTCHEROCENTRE_CLASS, FABLE_RETAIL_CTCHEROCENTRE_ONCREATE); the generated local tiny-body model is gone.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTCHEROCENTRE_CLASS
#define FABLE_RETAIL_CTCHEROCENTRE_ONCREATE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCHeroCentre.h"

void CTCHeroCentre::OnCreate()
{
    ParentThing->PeekBaseDef().GetSubDef(&PDef);
}
