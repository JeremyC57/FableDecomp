// CTCInterestingToVillagers::OnInitialActivate() -- fetch the CInterestingToVillagersDef from the parent thing's base def into PDef (then the base OnInitialActivate)
// Leaf: ?OnInitialActivate@CTCInterestingToVillagers@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DC83E.
// Callee: CDefClassBase::GetSubDef<CInterestingToVillagersDef> @ 0x004DC858 (Ego_r / FableWin ??$GetSubDef@VCInterestingToVillagersDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCInterestingToVillagersDef@@@@@Z), on the parent thing's base def
//   (CThing::PeekBaseDef, inline: `*PBaseDef`, the +0x70 word).
// Name fix (PLAN3 S2_SPLIT26S): the self is Ego_r.pdb / FableWin.pdb ?OnInitialActivate@CTCInterestingToVillagers@@EAEXXZ (release tc_register.obj, 29 bytes in Ego_r; private virtual (E)), the CTCBase slot-6 override
//   (??_7CTCInterestingToVillagers@@6B@ 0x012402F4 slot 6 = 0x004DC83E, rtti-vtables-full.tsv; Ego_r CTCInterestingToVillagers::PDef +0x0C, CDefPointer<CInterestingToVillagersDef const>); was ?OnCreate@CTCActionUseBuyHouse@@QAEXXZ.
//   The callee was the generated stand-in ?Register@Registrar@@QAEXPAUCMemberArg@@@Z (it goes with the self, as the class was wrong).
//   The class is the shared engine/CTCInterestingToVillagers.h; the generated local tiny-body model is gone.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGBASEDEF
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCInterestingToVillagers.h"
#pragma optimize("s", on)   // the size TU of the class registration code (tc_register.obj), as HEAD

void CTCInterestingToVillagers::OnInitialActivate()
{
    ParentThing->PeekBaseDef().GetSubDef(&PDef);
    CTCBase::OnInitialActivate();
}
