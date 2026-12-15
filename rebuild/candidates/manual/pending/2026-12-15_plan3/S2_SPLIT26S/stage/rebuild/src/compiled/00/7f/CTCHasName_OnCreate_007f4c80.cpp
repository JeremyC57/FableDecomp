// CTCHasName::OnCreate() -- fetch the CHasNameDef from the parent thing's base def into PDef
// Leaf: ?OnCreate@CTCHasName@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007F4C80.
// Retail bytes:  lea eax, [ecx + 0xc] ; mov ecx, dword ptr [ecx + 4] ; mov ecx, dword ptr [ecx + 0x70] ; push eax ; call 0x7f4c90 ; ret 
// Callee: CDefClassBase::GetSubDef<CHasNameDef> @ 0x007F4C90 (Ego_r / FableWin ??$GetSubDef@VCHasNameDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCHasNameDef@@@@@Z), on the parent thing's base def
//   (CThing::PeekBaseDef, inline: `*PBaseDef`, the +0x70 word).
// Name fix (PLAN3 S2_SPLIT26S): the self is Ego_r.pdb / FableWin.pdb ?OnCreate@CTCHasName@@UAEXXZ (release tc_has_name.obj, 19 bytes in Ego_r), the CTCBase slot-4 override
//   (??_7CTCHasName@@6B@ 0x01240AA4 slot 4 = 0x007F4C80, rtti-vtables-full.tsv; Ego_r CTCHasName::PDef +0x0C, CDefPointer<CHasNameDef const>); was ?OnCreate@CTCHasName@@QAEXXZ.
//   The class is the shared engine/CTCHasName.h (opt-ins FABLE_RETAIL_CTCHASNAME_NPCSHORTNAME, FABLE_RETAIL_CTCHASNAME_ONCREATE); the generated local tiny-body model is gone.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTCHASNAME_NPCSHORTNAME
#define FABLE_RETAIL_CTCHASNAME_ONCREATE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCHasName.h"

void CTCHasName::OnCreate()
{
    ParentThing->PeekBaseDef().GetSubDef(&PDef);
}
