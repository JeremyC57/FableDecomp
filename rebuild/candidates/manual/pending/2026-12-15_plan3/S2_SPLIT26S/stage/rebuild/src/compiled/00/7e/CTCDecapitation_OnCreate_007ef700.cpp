// CTCDecapitation::OnCreate() -- fetch the decapitation def from the parent thing's base def into PDef
// Leaf: ?OnCreate@CTCDecapitation@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007EF700, oracle length 16 bytes.
// Retail bytes:  lea eax, [ecx + 0x10] ; mov ecx, dword ptr [ecx + 4] ; mov ecx, dword ptr [ecx + 0x70] ; push eax ; call 0x7efc50 ; ret 
// Callee: CDefClassBase::GetSubDef<CDecapitationDef> @ 0x007EFC50 (Ego_r / FableWin ??$GetSubDef@VCDecapitationDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCDecapitationDef@@@@@Z,
//   PLAN3 S2_SPLIT26), on the parent thing's base def (CThing::PeekBaseDef, inline: `*PBaseDef`, the +0x70 word).
// Name fix (PLAN3 S2_SPLIT26S): the self is Ego_r.pdb / FableWin.pdb ?OnCreate@CTCDecapitation@@UAEXXZ (release tc_decapitation.obj, 19 bytes
//   in Ego_r), the CTCBase slot-4 override (??_7CTCDecapitation@@6B@ 0x01240534 slot 4 = 0x007EF700, rtti-vtables-full.tsv); was the
//   generated non-virtual ?OnCreate@CTCDecapitation@@QAEXXZ. The class is the shared engine/CTCDecapitation.h (Ego_r: Decapitated +0x0C,
//   PDef CDefPointer<CDecapitationDef const> +0x10), its OnCreate declared under FABLE_RETAIL_CTCDECAPITATION_ONCREATE; the generated
//   local tiny-body model is gone.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTCDECAPITATION_ONCREATE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCDecapitation.h"

void CTCDecapitation::OnCreate()
{
    ParentThing->PeekBaseDef().GetSubDef(&PDef);
}
