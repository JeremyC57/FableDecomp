#ifndef FABLE_ENGINE_CCREATUREACTION_HOBBESPELLCASTERAIM_H
#define FABLE_ENGINE_CCREATUREACTION_HOBBESPELLCASTERAIM_H
// CCreatureAction_HobbeSpellcasterAim (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x01263CF4, 81 slots: slot 0 the deleting destructor, FinishAction 4, Clone 11 and Initialise 12; the other slots are the base's.
// Names and order: FableWin.pdb class record; the names also in Ego_r.pdb. RTTI: CCreatureAction_HobbeSpellcasterAim : CCreatureAction_GenericAimProjectileWeapon. Layout: PEffect of Ego_r.pdb behind the base (0x114).
#ifndef FABLE_RETAIL_VT_CCREATUREACTION_GENERICAIMPROJECTILEWEAPON
#define FABLE_RETAIL_VT_CCREATUREACTION_GENERICAIMPROJECTILEWEAPON                                 // the base with its whole list of virtual functions
#endif
#include "engine/CCreatureAction_GenericAimProjectileWeapon.h"
#include "engine/CIntelligentPointer.h"
class CThing;
class CCreatureAction_HobbeSpellcasterAim : public CCreatureAction_GenericAimProjectileWeapon {
public:
#ifdef FABLE_RETAIL_CCREATUREACTION_HOBBESPELLCASTERAIM_INLINE_CTOR
    CCreatureAction_HobbeSpellcasterAim() { }    // 0x006F5A70
#else
    CCreatureAction_HobbeSpellcasterAim();    // 0x006F5A70
#endif
#ifdef FABLE_RETAIL_CCREATUREACTION_HOBBESPELLCASTERAIM_COPY_CTOR
    CCreatureAction_HobbeSpellcasterAim(const CCreatureAction_HobbeSpellcasterAim& other);    // 0x006F8890
#endif
    virtual CCreatureActionBase* Clone() const;    // slot 11, 0x006F8860
    virtual void Initialise();    // slot 12, 0x008C9BA0
    virtual void FinishAction();    // slot 4, 0x008C99C0
    CIntelligentPointer<CThing> PEffect;    // +0x114
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_HobbeSpellcasterAim) == 0x11c);
#endif
