#ifndef FABLE_ENGINE_CCREATUREACTION_SHEATHEITEMTOINVENTORY_H
#define FABLE_ENGINE_CCREATUREACTION_SHEATHEITEMTOINVENTORY_H
// CCreatureAction_SheatheItemToInventory (new shared header, w22 agent2012, row 0x006DE280 CTCTrophy::TerminateMinigame): the action that
// puts an item a creature holds back into its inventory. RTTI .?AVCCreatureAction_SheatheItemToInventory@@, vtable 0x0125C83C (slot 3
// PerformAction 0x0069F4F0, slot 4 FinishAction 0x0069F670, slot 12 Clone 0x0069F480; rebuild/manifest/rtti-vtables.tsv); derived from the
// retail CCreatureActionBase (FABLE_RETAIL_CCREATUREACTIONBASE, sizeof 0xA8). Ego_r.pdb member (struct_layouts_egor.tsv, sizeof 188 there):
// PFollowUpAction (CCountedPointer<CCreatureActionBase>) at Ego_r +0xB4 = retail +0xA8 (the base is 12 bytes smaller in retail, as for
// CCreatureAction_UnsheatheItemFromInventory); retail sizeof 0xB0 (TerminateMinigame's temporary spans [esp+24h]..[esp+0D4h], the end of
// its 0xC4-byte frame). Ego_r.pdb / FableWin.pdb methods:
//   ??0CCreatureAction_SheatheItemToInventory@@QAE@AAVCThingCreatureBase@@PAVCCreatureActionBase@@J@Z   retail 0x0069FFD0 (`push 64h ;
//     push 0 ; push creature ; lea ecx,<tmp> ; call`, 0x006DE2F9)
//   ??0CCreatureAction_SheatheItemToInventory@@QAE@AAVCThingCreatureBase@@ABVCCharString@@PAVCCreatureActionBase@@J@Z
//   ??1CCreatureAction_SheatheItemToInventory@@UAE@XZ (retail 0x0048C950, the copy TerminateMinigame calls for the temporary),
//   Initialise / PerformAction / FinishAction (UAEXXZ), the private Clone (EBEPAVCCreatureActionBase@@XZ) and the private static
//   GetAnimationToUse (CI?AVCCharString@@ABVCThing@@@Z). Declarations only.
#ifndef FABLE_RETAIL_CCREATUREACTIONBASE
#error engine/CCreatureAction_SheatheItemToInventory.h needs the retail CCreatureActionBase: define FABLE_RETAIL_CCREATUREACTIONBASE
#else
#include <stddef.h>
#include "rebuild_abi.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCountedPointer.h"
class CThing; class CThingCreatureBase; class CCharString;
class CCreatureAction_SheatheItemToInventory : public CCreatureActionBase {
public:
    CCreatureAction_SheatheItemToInventory(CThingCreatureBase& creature, CCreatureActionBase* followUp, long priority);   // 0x0069FFD0
    CCreatureAction_SheatheItemToInventory(CThingCreatureBase& creature, const CCharString& animation, CCreatureActionBase* followUp,
                                           long priority);
#ifndef FABLE_RETAIL_CCREATUREACTION_SHEATHEITEMTOINVENTORY_IMPLICIT_DTOR
    virtual ~CCreatureAction_SheatheItemToInventory();                        // 0x0048C950
#else
    // Retail opt-in (NF77, row 0x0048C950): the destructor is the implicit one (virtual through CCreatureActionBase). Its retail COMDAT
    // 0x0048C950 stores no vptr (push esi ; mov esi,ecx ; <PFollowUpAction release inline> ; mov ecx,esi ; pop esi ; jmp 0x00693EF0), which
    // only the compiler-generated destructor gives: a user-declared one stores the vptr first (GOTCHAS 73). Name unchanged (??1...@@UAE@XZ).
#endif
#ifdef FABLE_RETAIL_CCREATUREACTION_SHEATHEITEMTOINVENTORY_COPYCTOR_DECL
    // Opt-in (agent DEF9, 2026-12-06, run trophy: rows 0x006DD980 / 0x006DFCE0 / 0x006DF9B0): FableWin.pdb ??0CCreatureAction_SheatheItemToInventory@@QAE@ABV0@@Z,
    // out of line in retail at 0x006A0C50 (landed; base copy ctor call 0x0062EBC0, vptr, PFollowUpAction copy). CCreatureAction_SheatheTrophy::Clone
    // 0x006DFCE0 calls it (`call 0x006A0C50`); left implicit, VC7.1 inlines it into Clone (83 v 47 bytes) and the TU gains NEQ copies of the
    // CCreatureActionBase / CIntelligentPointer copy machinery (pk). Declaration only, no layout change (R1 "if possible": the bytes need it).
    CCreatureAction_SheatheItemToInventory(const CCreatureAction_SheatheItemToInventory& other);   // 0x006A0C50
#endif
    virtual void Initialise();
    virtual void PerformAction();                                             // 0x0069F4F0
    virtual void FinishAction();                                              // 0x0069F670
private:
    virtual CCreatureActionBase* Clone() const;                               // 0x0069F480
    static CCharString __fastcall GetAnimationToUse(const CThing& creature);
    CCountedPointer<CCreatureActionBase> PFollowUpAction;                     // +0xA8
};
FABLE_STATIC_ASSERT_AT(38, sizeof(CCreatureAction_SheatheItemToInventory) == 0xB0);
#endif
#endif // FABLE_ENGINE_CCREATUREACTION_SHEATHEITEMTOINVENTORY_H
