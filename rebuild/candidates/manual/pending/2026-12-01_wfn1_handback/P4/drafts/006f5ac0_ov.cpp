// CCreatureAction_HobbeSpellcasterFire::CCreatureAction_HobbeSpellcasterFire() -- base CCreatureAction_GenericFireProjectileWeapon() then this class's vtable
// Leaf: ??0CCreatureAction_HobbeSpellcasterFire@@QAE@XZ
// WN1D probe (wfn1 P4, 2026-12-01; overlay ov/5ac0): the base from the shared header (VIRTUAL_MODEL branch of
//   engine/CCreatureAction_GenericFireProjectileWeapon.h with a nested opt-in declaring its out-of-line default constructor, Ego_r + FableWin
//   ??0CCreatureAction_GenericFireProjectileWeapon@@QAE@XZ 0x008BFA40); CCreatureAction_HobbeSpellcasterFire has no engine header (RTTI
//   : CCreatureAction_GenericFireProjectileWeapon), so its overrides (FableWin: PerformAction, Clone) are declared here.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_GENERICFIREPROJECTILEWEAPON_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_GENERICFIREPROJECTILEWEAPON_CTOR
#include "engine/CCreatureAction_GenericFireProjectileWeapon.h"

class CCreatureAction_HobbeSpellcasterFire : public CCreatureAction_GenericFireProjectileWeapon {
public:
    CCreatureAction_HobbeSpellcasterFire();
    virtual void PerformAction();
    virtual CCreatureActionBase* Clone() const;
};

CCreatureAction_HobbeSpellcasterFire::CCreatureAction_HobbeSpellcasterFire()
    : CCreatureAction_GenericFireProjectileWeapon()
{
}
