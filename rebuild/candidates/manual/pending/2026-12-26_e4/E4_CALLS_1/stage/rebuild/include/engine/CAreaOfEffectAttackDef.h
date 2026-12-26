#ifndef FABLE_ENGINE_CAREAOFEFFECTATTACKDEF_H
#define FABLE_ENGINE_CAREAOFEFFECTATTACKDEF_H
// Members: Ego_r.pdb type record of CAreaOfEffectAttackDef (four members after the CParentDefClassBase part; retail base size 0x3C).
#include "engine/CParentDefClassBase.h"
class CAreaOfEffectAttackDef : public CParentDefClassBase {
public:
    static CCharString FABLE_FASTCALL StatGetTypeName() { return CCharString("CAreaOfEffectAttackDef"); }
    long  TrapIndex;                                         // +0x3c
    long  ExplosionIndex;                                    // +0x40
    float ObstructionRadius;                                 // +0x44
    float ObstructionLifeTime;                               // +0x48
#ifdef FABLE_RETAIL_CAREAOFEFFECTATTACKDEF_DEF_OVERRIDES
    // Opt-in (row 0x004E3F7B): the class's own functions in the class table 0x0124318C of Fable.exe, as the class records of both PDBs declare them. Declarations only.
    virtual void Transfer(class CPersistContext&);            // slot 18 0x004E3F7B
    virtual void Copy(const CDefClassBase*);                  // slot 19 0x004E6CC1
    virtual unsigned long GetSizeofClass();                   // slot 20 0x004E3F77
#endif
#ifdef FABLE_RETAIL_CAREAOFEFFECTATTACKDEF_ASSIGN
    // Opt-in (row 0x004E6CC6): ??4CAreaOfEffectAttackDef@@QAEAAV0@ABV0@@Z, compiler-generated in the type records of Ego_r.pdb and FableWin.pdb. The row
    // writes the member-wise body out as an inline function. Declaration only; no layout change.
public: CAreaOfEffectAttackDef& operator=(const CAreaOfEffectAttackDef& other);
#endif
};
FABLE_STATIC_ASSERT_AT(13, sizeof(CAreaOfEffectAttackDef) == 0x4c);
#endif
