// CCreatureAction_ShowToSheatheTrophy::FinishAction() -- finish showing the trophy, then hand the creature a stack-built
// CCreatureAction_SheatheTrophy (sheathe item to inventory, no follow-up, priority 1002)
// Leaf: ?FinishAction@CCreatureAction_ShowToSheatheTrophy@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006DD980, 153 bytes. Identity: Ego_r.pdb / FableWin.pdb ?FinishAction@CCreatureAction_ShowToSheatheTrophy@@UAEXXZ.
// Callees: ?FinishAction@CCreatureAction_ShowTrophy@@UAEXXZ 0x00845850 (direct base call), ?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ
//   0x00A01B50 (PCreature +0x08, twice), ??0CCreatureAction_SheatheItemToInventory@@QAE@AAVCThingCreatureBase@@PAVCCreatureActionBase@@J@Z 0x0069FFD0,
//   ?SetCurrentAction@CThingCreatureBase@@QAE_NABVCCreatureActionBase@@@Z 0x006644F0, operator delete 0x00BFE9BC, ??1CCreatureActionBase@@UAE@XZ 0x00693EF0.
// Port (agent DEF9, 2026-12-06; NAME_FIXES_QUEUE PRIORITY def11, DEF8 ruling 3): the row-local CCreatureActionBase / CCountedPointer /
//   CIntelligentPointer / SheatheItemToInventory / ShowTrophy models (and the made-up `v00` virtual of the local SheatheTrophy) are replaced by the
//   shared headers with EXISTING opt-ins: engine/CCreatureActionBase.h (PCREATURE), engine/CCreatureAction_SheatheItemToInventory.h (R1
//   IMPLICIT_DTOR, as the landed 0x0048C950), engine/CCreatureAction_ShowTrophy.h (SHOWTROPHY_USE), engine/CThingCreatureBase.h, plus ONE add-only opt-in on the granted
//   engine/CCreatureAction_SheatheItemToInventory.h: FABLE_RETAIL_CCREATUREACTION_SHEATHEITEMTOINVENTORY_COPYCTOR_DECL (the out-of-line copy ctor 0x006A0C50).
// Classes without an engine header (the no-header precedent, BRIEF_COMMON step 2; Ego_r / FableWin name sets):
//   CCreatureAction_SheatheTrophy : CCreatureAction_SheatheItemToInventory, vftable 0x0125FB14 (RTTI), 0xB0 bytes, overriding slot 0 (??_G
//   0x006DF9B0) and slot 11 Clone (?Clone@CCreatureAction_SheatheTrophy@@UBEPAVCCreatureActionBase@@XZ 0x006DFCE0) only; its ctor
//   ??0CCreatureAction_SheatheTrophy@@QAE@AAVCThingCreatureBase@@@Z is inline in retail (base ctor (owner, 0, 1002), then the vptr store);
//   dtor compiler-generated (no vptr store at scope end). CCreatureAction_ShowToSheatheTrophy : CCreatureAction_ShowTrophy.
//   Option S unit: the thin rows 0x006DFCE0 (Clone) and 0x006DF9B0 (??_G) include this file.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE
#define FABLE_RETAIL_CCREATUREACTION_SHEATHEITEMTOINVENTORY_IMPLICIT_DTOR
#define FABLE_RETAIL_CCREATUREACTION_SHOWTROPHY_USE
#define FABLE_RETAIL_CCREATUREACTION_SHEATHEITEMTOINVENTORY_COPYCTOR_DECL
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_SheatheItemToInventory.h"
#include "engine/CCreatureAction_ShowTrophy.h"

class CCreatureAction_SheatheTrophy : public CCreatureAction_SheatheItemToInventory {
public:
    CCreatureAction_SheatheTrophy(CThingCreatureBase& creature) : CCreatureAction_SheatheItemToInventory(creature, 0, 1002) { }
    virtual CCreatureActionBase* Clone() const;                                // 0x006DFCE0 (vftable slot 11)
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_SheatheTrophy) == 0xB0);

class CCreatureAction_ShowToSheatheTrophy : public CCreatureAction_ShowTrophy {
public:
    virtual void FinishAction();                                               // 0x006DD980
};

void CCreatureAction_ShowToSheatheTrophy::FinishAction()
{
    CCreatureAction_ShowTrophy::FinishAction();
    CCreatureAction_SheatheTrophy sheathe(*PCreature.Get());
    PCreature.Get()->SetCurrentAction(sheathe);
}

CCreatureActionBase* CCreatureAction_SheatheTrophy::Clone() const
{
    return new CCreatureAction_SheatheTrophy(*this);
}
