#ifndef FABLE_ENGINE_CMELEECOMBATABILITYDEF_H
#define FABLE_ENGINE_CMELEECOMBATABILITYDEF_H
#ifdef FABLE_RETAIL_CDRAWABILITYBUTTONS_WEAPONABILITIES_PASS27
#include "engine/CParentDefClassBase.h"
#include "engine/CDefString.h"
#include "engine/EWeaponClass.h"
#include "engine/CHeroAbilityStatPackage.h"
#include "stlport/fable_containers.h"
// Ego_r and FableWin field lists, retail RTTI and virtual table 0x01234D5C.
class CMeleeCombatAbilityDef : public CParentDefClassBase {
public:
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#ifdef FABLE_RETAIL_CMELEECOMBATABILITYDEF_ASSIGN_DECL
    CMeleeCombatAbilityDef& operator=(const CMeleeCombatAbilityDef& other);   // opt-in (row 0x0046244C): 0x00462451, called out of line. Declaration only.
#endif
    CDefString FlourishAnimName;
    CDefString FlourishResponseAnimName;
    float DamageMultiplier;
    bool Flourish;
    bool BlockCounter;
    long AbilityButtonGraphicOverride;
    std::vector<EWeaponClass> ValidWeaponClasses;
    bool Decapitate;
    long KnockDownEffects;
    bool EvadeAllHits;
    bool CauseRecoil;
    CHeroAbilityStatPackage StatsNeeded;
    long ComboMultiplierLowerBound;
    long ComboMultiplierUpperBound;
#ifdef FABLE_RETAIL_CMELEECOMBATABILITYDEF_ISABILITYVALID
    // Opt-in (row 0x00736590): Ego_r.pdb 0x0090EB90 + FableWin.pdb 0x02ADDD00 ?IsAbilityValid@CMeleeCombatAbilityDef@@QBE_NABVCThing@@@Z, out of line in
    // retail (0x008E7040). Declaration only: no layout change.
    bool IsAbilityValid(const class CThing& thing) const;
#endif
#ifdef FABLE_RETAIL_CMELEECOMBATABILITYDEF_ALLOC
// Opt-in (agent DEF, 2026-12-06, row 0x004625E2 CMeleeCombatAbilityDef::Alloc): the static allocator ?Alloc@CMeleeCombatAbilityDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CMELEECOMBATABILITYDEF_CTOR_DECL
    // Opt-in (agent DEF, 2026-12-06, row 0x004625E2 CMeleeCombatAbilityDef::Alloc): declaration only, no layout change. ??0CMeleeCombatAbilityDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the
    // landed out-of-line default constructor 0x00458C19; Alloc reaches it by a tail `jmp` after operator new.
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
public:
    CMeleeCombatAbilityDef();
#endif
};
FABLE_STATIC_ASSERT_AT(30, sizeof(CMeleeCombatAbilityDef) == 0x7c);
FABLE_STATIC_ASSERT_AT(31, offsetof(CMeleeCombatAbilityDef, AbilityButtonGraphicOverride) == 0x4c);
#endif
#endif
