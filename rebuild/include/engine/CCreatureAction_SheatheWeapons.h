#ifndef FABLE_ENGINE_CCREATUREACTION_SHEATHEWEAPONS_H
#define FABLE_ENGINE_CCREATUREACTION_SHEATHEWEAPONS_H
// CCreatureAction_SheatheWeapons (new shared header, chunk 2026, row 0x0092DA20 CAIStateGroup_MinionSleep::Update). RTTI
// .?AVCCreatureAction_SheatheWeapons@@ : CCombatActionBase (vtable 0x01282CEC). Ego_r.pdb / FableWin.pdb
// ??0CCreatureAction_SheatheWeapons@@QAE@AAVCThingCreatureBase@@@Z (out of line in retail at 0x008CC370, landed; already bound by that
// spelling) and member PlayedSound (Ego_r +0x12C = retail +0x114 after the CCombatActionBase container shrink; the landed ctor stores
// it there). No user destructor (both PDBs list none): a temporary's destruction calls ~CCombatActionBase 0x0062E900 (0x0092DDE0).
// Needs the retail CCombatActionBase (engine/CCombatActionBase.h, FABLE_RETAIL_CCREATUREACTIONBASE).
#include "rebuild_abi.h"
#include "engine/CCombatActionBase.h"
class CThingCreatureBase;
class CCreatureAction_SheatheWeapons : public CCombatActionBase {
public:
#ifdef FABLE_RETAIL_CCREATUREACTION_SHEATHEWEAPONS_INLINE_CTOR
    // Opt-in (account C, 2026-12-25), off by default: the constructor where Fable.exe expands it (0x008CBF00).
    CCreatureAction_SheatheWeapons(CThingCreatureBase& creature) : CCombatActionBase(creature, 0, CSoundPair()), PlayedSound(false) { }
#else
    CCreatureAction_SheatheWeapons(CThingCreatureBase& creature);        // 0x008CC370
#endif
#if defined(FABLE_RETAIL_CAISTATEGROUP_GOSSIP) || defined(FABLE_RETAIL_VT_CCREATUREACTION_SHEATHEWEAPONS)   // VT_ (account C, 2026-12-25): the whole class table
    // Retail opt-in (Codex pass22,row0090E5D0): both original complete class records.
    virtual void Initialise();
    virtual void PerformAction();
    virtual CCreatureActionBase* Clone() const;
#endif
private:
    bool PlayedSound;                                                    // +0x114
};
FABLE_STATIC_ASSERT_AT(18, sizeof(CCreatureAction_SheatheWeapons) == 0x118);
#endif // FABLE_ENGINE_CCREATUREACTION_SHEATHEWEAPONS_H
