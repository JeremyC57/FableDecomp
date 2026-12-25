#ifndef FABLE_ENGINE_CBALVERINEBATTLEDEF_H
#define FABLE_ENGINE_CBALVERINEBATTLEDEF_H
// Members: Ego_r.pdb type record of CBalverineBattleDef (three members after the CParentDefClassBase part; retail base size 0x3C).
#include "engine/CParentDefClassBase.h"
class CBalverineBattleDef : public CParentDefClassBase {
public:
    static CCharString FABLE_FASTCALL StatGetTypeName() { return CCharString("CBalverineBattleDef"); }
    float SecondsBetweenLunges;                              // +0x3c
    float LungeAttackDamage;                                 // +0x40
    float TimeInTrees;                                       // +0x44
#ifdef FABLE_RETAIL_CBALVERINEBATTLEDEF_DEF_OVERRIDES
    // Opt-in (row 0x004E3C24): the class's own functions in the class table 0x01242F74 of Fable.exe, as the class records of both PDBs declare them. Declarations only.
    virtual void Transfer(class CPersistContext&);            // slot 18 0x004E3C24
    virtual void Copy(const CDefClassBase*);                  // slot 19 0x004E4857
    virtual unsigned long GetSizeofClass();                   // slot 20 0x004E3C20
#endif
};
FABLE_STATIC_ASSERT_AT(12, sizeof(CBalverineBattleDef) == 0x48);
#endif
