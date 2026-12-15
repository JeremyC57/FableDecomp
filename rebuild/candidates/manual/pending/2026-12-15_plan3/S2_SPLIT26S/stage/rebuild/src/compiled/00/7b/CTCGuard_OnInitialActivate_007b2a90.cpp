// CTCGuard::OnInitialActivate() -- fetch the CGuardDef from the parent thing's base def into PDef (then the base OnInitialActivate)
// Leaf: ?OnInitialActivate@CTCGuard@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007B2A90.
// Callee: CDefClassBase::GetSubDef<CGuardDef> @ 0x007B44E0 (Ego_r / FableWin ??$GetSubDef@VCGuardDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCGuardDef@@@@@Z), on the parent thing's base def
//   (CThing::PeekBaseDef, inline: `*PBaseDef`, the +0x70 word).
// Name fix (PLAN3 S2_SPLIT26S): the self is Ego_r.pdb / FableWin.pdb ?OnInitialActivate@CTCGuard@@UAEXXZ (release tc_guard.obj, 29 bytes in Ego_r), the CTCBase slot-6 override
//   (??_7CTCGuard@@6B@ 0x0126D80C slot 6 = 0x007B2A90, rtti-vtables-full.tsv; Ego_r CTCGuard::PDef +0x0C, CDefPointer<CGuardDef const>); was ?OnCreate@CTCActionUseBuyHouse@@QAEXXZ.
//   The callee was the generated stand-in ?DoThing@SomeInner@@QAEXPAUVec3@@@Z (it goes with the self, as the class was wrong).
//   The class is the shared engine/CTCGuard.h (opt-ins FABLE_RETAIL_GUARD_REACT_TO_BRIBE_PASS27, FABLE_RETAIL_CTCGUARD_ONINITIALACTIVATE); the generated local tiny-body model is gone.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_GUARD_REACT_TO_BRIBE_PASS27
#define FABLE_RETAIL_CTCGUARD_ONINITIALACTIVATE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCGuard.h"

void CTCGuard::OnInitialActivate()
{
    ParentThing->PeekBaseDef().GetSubDef(&PDef);
    CTCBase::OnInitialActivate();
}
