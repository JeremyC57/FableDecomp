// CTCActionUseReadable::OnCreate() -- fetch the CReadableDef from the parent thing's base def into PDef after the base OnCreate
// Leaf: ?OnCreate@CTCActionUseReadable@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007E8140.
// Callee: CDefClassBase::GetSubDef<CReadableDef> @ 0x007E8200 (Ego_r / FableWin ??$GetSubDef@VCReadableDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCReadableDef@@@@@Z), on the parent thing's base def
//   (CThing::PeekBaseDef, inline: `*PBaseDef`, the +0x70 word).
// Name fix (PLAN3 S2_SPLIT26S): the self is Ego_r.pdb / FableWin.pdb ?OnCreate@CTCActionUseReadable@@UAEXXZ (release tc_action_use_readable.obj, 28 bytes in Ego_r), the CTCBase slot-4 override
//   (??_7CTCActionUseReadable@@6B@ 0x0123F234 slot 4 = 0x007E8140, rtti-vtables-full.tsv; Ego_r CTCActionUseReadable::PDef +0x14, CDefPointer<CReadableDef const>); was ?OnCreate@Owner@@QAEXXZ.
//   The callee was the generated stand-in ?Consume@Consumer@@QAEXPAH@Z (it goes with the self, as the class was wrong).
//   The class is the shared engine/CTCActionUseReadable.h (opt-ins FABLE_RETAIL_CTCACTIONUSEBASE_ONCREATE, FABLE_RETAIL_CTCACTIONUSEREADABLE_PASS24, FABLE_RETAIL_CREADABLEDEF_USEINFO_PASS24, FABLE_RETAIL_CTCACTIONUSEREADABLE_ONCREATE); the generated local tiny-body model is gone.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTCACTIONUSEBASE_ONCREATE
#define FABLE_RETAIL_CTCACTIONUSEREADABLE_PASS24
#define FABLE_RETAIL_CREADABLEDEF_USEINFO_PASS24
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCACTIONUSEREADABLE_ONCREATE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCActionUseReadable.h"

void CTCActionUseReadable::OnCreate()
{
    CTCActionUseBase::OnCreate();
    ParentThing->PeekBaseDef().GetSubDef(&PDef);
}
