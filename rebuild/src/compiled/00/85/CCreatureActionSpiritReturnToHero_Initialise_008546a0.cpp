// Byte-exact reconstruction of CCreatureAction_SpiritReturnToHero::Initialise @ 0x008546a0
// Leaf: ?Initialise@CCreatureAction_SpiritReturnToHero@@UAEXXZ
// Flags: /Oa
//   (the catalog CompilerFlags extra of this row, stated so name_gate compiles it as the catalog does)
// Naming wave 18: the global stand-in g_spiritValue (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Port (wfr3 C14, u28): the made-up free __fastcall CCreatureAction_SpiritReturnToHero_Initialise over a flattened view becomes the virtual
//   override on engine/CCreatureAction_SpiritReturnToHero.h (FABLE_RETAIL_CCREATUREACTION_SPIRITRETURNTOHERO_VIRTUAL_MODEL: vftable 0x01275C54
//   slot 12 = 0x008546A0 ?Initialise@CCreatureAction_SpiritReturnToHero@@UAEXXZ, FableWin.pdb + Ego_r.pdb), the base call is the qualified
//   ?Initialise@CCreatureActionBase@@UAEXXZ (0x00694D10), and the two stores are the protected CCreatureActionBase members ActionTime (+0x14)
//   and TotalTime (+0x10) of engine/CCreatureActionBase.h (FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS; CBaseObject 8 + PCreature 8).
//   CMainGameComponent comes from engine/CMainGameComponent.h instead of the row-local view.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTION_SPIRITRETURNTOHERO_VIRTUAL_MODEL
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_SpiritReturnToHero.h"
#include "engine/CMainGameComponent.h"

void CCreatureAction_SpiritReturnToHero::Initialise()
{
    CCreatureActionBase::Initialise();
    ActionTime = 0;
    TotalTime = (long)(float)CMainGameComponent::GetConstantFPS();
}
