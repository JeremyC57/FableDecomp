#ifndef FABLE_ENGINE_CCREATUREACTION_HOBBESPELLCASTERFIRE_H
#define FABLE_ENGINE_CCREATUREACTION_HOBBESPELLCASTERFIRE_H
// CCreatureAction_HobbeSpellcasterFire (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x01263E3C, 81 slots: slot 0 the deleting destructor, PerformAction 3 and Clone 11; the other slots are the base's.
// Names and order: FableWin.pdb class record; the names also in Ego_r.pdb. RTTI: CCreatureAction_HobbeSpellcasterFire : CCreatureAction_GenericFireProjectileWeapon. Layout: no member of its own (Ego_r.pdb).
#ifndef FABLE_RETAIL_VT_CCREATUREACTION_GENERICFIREPROJECTILEWEAPON
#define FABLE_RETAIL_VT_CCREATUREACTION_GENERICFIREPROJECTILEWEAPON                                 // the base with its whole list of virtual functions
#endif
#include "engine/CCreatureAction_GenericFireProjectileWeapon.h"
class CThing;
class CCreatureAction_HobbeSpellcasterFire : public CCreatureAction_GenericFireProjectileWeapon {
public:
#ifdef FABLE_RETAIL_CCREATUREACTION_HOBBESPELLCASTERFIRE_INLINE_CTOR
    CCreatureAction_HobbeSpellcasterFire() { }    // 0x006F5AC0
#else
    CCreatureAction_HobbeSpellcasterFire();    // 0x006F5AC0
#endif
    virtual CCreatureActionBase* Clone() const;    // slot 11, 0x006F88E0
    virtual void PerformAction();    // slot 3, 0x008C9C80
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_HobbeSpellcasterFire) == 0x114);
#endif
