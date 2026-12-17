// Leaf: ?Transfer@CAbilityDef@@UAEXAAVCPersistContext@@@Z
// PLAN5 agent A (2026-12-17, P4A_TR1; coordinator ruling on the Transfer<>() unit): CAbilityDef::Transfer is the RTTI slot 18 body of
//   CAbilityDef (0x012328E4); the PDB spelling ?Transfer@CAbilityDef@@UAEXAAVCPersistContext@@@Z is in Ego_r and FableWin. The member
//   transfer binds the one-argument template ??$Transfer@W4EHeroAbility@@@CPersistContext@@QAEXAAW4EHeroAbility@@@Z (0x00452E01).
//   Layout from the PDB: CAbilityDef is 0x2C bytes, EHeroAbility Ability at +0x28. Was the __fastcall stand-in
//   ?CAbilityDef_Transfer@@YIXPAVCAbilityDef@@PAXPAUCTransferData@@@Z with a CTransferData::Accept callee.
#pragma optimize("s",on)
enum EHeroAbility { EHeroAbility_Force32 = 0x7fffffff };
#include "engine/CPersistContext.h"                 // template <class T> void Transfer(T&): 0x00452E01 Transfer<EHeroAbility>

class CAbilityDef { public:
    virtual void Transfer(CPersistContext& context);
    char _base04[0x24];
    EHeroAbility Ability;                           // +0x28
};

void CAbilityDef::Transfer(CPersistContext& context)
{
    context.Transfer(Ability);
}
