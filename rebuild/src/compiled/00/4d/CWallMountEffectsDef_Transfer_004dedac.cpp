// Leaf: ?Transfer@CWallMountEffectsDef@@UAEXAAVCPersistContext@@@Z
// PLAN5 agent A (2026-12-17, P4A_TR1; coordinator ruling on the Transfer<>() unit): CWallMountEffectsDef::Transfer is the RTTI slot 18
//   body of CWallMountEffectsDef (0x0123D74C); the PDB spelling ?Transfer@CWallMountEffectsDef@@UAEXAAVCPersistContext@@@Z is in Ego_r
//   and FableWin. The member transfers bind the one-argument template spellings ??$Transfer@T@CPersistContext@@QAEXAAT@Z
//   (0x004DEDDA EWallMountEffects, 0x00431061 float, 0x00431102 long). Layout from the PDB: CWallMountEffectsDef is 0x34 bytes,
//   Effect +0x28, HealingAmount +0x2C, SecondsBetweenEffectUsesAllowed +0x30. Was the __fastcall stand-in
//   ?CWallMountEffectsDef_Transfer@@YIXPAVCTCNoiseDef@@PAXPAVCPersistContext@@@Z (callee ?Transfer_004dedda@CPersistContext@@QAEXPAH@Z).
#pragma optimize("s",on)
enum EWallMountEffects { EWallMountEffects_Force32 = 0x7fffffff };
class CPersistContext { public:                     // typed transfer helpers: each starts `push 0x122d70e ; call 0x404500` (CheckCRC)
    template <class T> void Transfer(T& value);     // 0x004DEDDA, 0x00431061 (float), 0x00431102 (long)
};

class CWallMountEffectsDef { public:
    virtual void Transfer(CPersistContext& context);
    char _base04[0x24];
    EWallMountEffects Effect;                       // +0x28
    float HealingAmount;                            // +0x2C
    long SecondsBetweenEffectUsesAllowed;           // +0x30
};

void CWallMountEffectsDef::Transfer(CPersistContext& context)
{
    context.Transfer(Effect);
    context.Transfer(HealingAmount);
    context.Transfer(SecondsBetweenEffectUsesAllowed);
}
