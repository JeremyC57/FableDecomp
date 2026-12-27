#ifndef FABLE_ENGINE_CFEATDEF_H
#define FABLE_ENGINE_CFEATDEF_H
// Original Ego_r and FableWin class records; retail member offsets verified by
// CScriptDef construction and reverse array destruction at 00f28f90/00f29530.
#include "engine/CSubDefClassBase.h"
#include "engine/CDefString.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
enum EFeatAttackType { FAT_ATTACK_ANY = 0, FAT_ATTACK_SWORD = 1, FAT_ATTACK_BOW = 2, FAT_ATTACK_HANDS = 3, FAT_ATTACK_WILL = 4 };
class CFeatDef : public CSubDefClassBase {
public:
#ifndef FABLE_RETAIL_CFEATDEF_IMPLICIT_CTOR
    CFeatDef();
#endif  // Opt-in (row 0x00F344C0): the default constructor is compiler-generated in Ego_r.pdb and FableWin.pdb.
#ifdef FABLE_RETAIL_CFEATDEF_EMIT_VFTABLE
    // Opt-in (row 0x00F2D300, the deleting destructor). Fidelity: scaffolding, not retail -- a constructor without a retail counterpart, so that the unit
    // emits the vftable and with it ??_G, and no copy of the real constructors, whose homes are their own rows.
    struct EmitVftable;
    CFeatDef(EmitVftable*) { }
#endif
#ifndef FABLE_RETAIL_CFEATDEF_IMPLICIT_CTOR
    CFeatDef(const CFeatDef&);
#endif
    CFeatDef& operator=(const CFeatDef&);
#ifndef FABLE_RETAIL_CFEATDEF_IMPLICIT_DTOR
    virtual ~CFeatDef();
#endif
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    static CDefClassBase* __fastcall Alloc();
    static CCharString __fastcall StatGetTypeName();
    virtual void Transfer(CPersistContext&);
    CDefString FeatName; // +0x0028
    CDefString Verb; // +0x002c
    float TimeLimit; // +0x0030
    long TargetNumber; // +0x0034
    long GoldReward; // +0x0038
    long XPReward; // +0x003c
    CDefString ItemReward; // +0x0040
    bool NoBlocking; // +0x0044
    EFeatAttackType KN_AttackType; // +0x0048
    bool KN_Perfect; // +0x004c
    long KN_CreatureType; // +0x0050
    CDefString GF_FromRegion; // +0x0054
    CDefString GF_ToRegion; // +0x0058
    bool GF_NoTeleporting; // +0x005c
    CDefString CO_ItemName; // +0x0060
};
FABLE_STATIC_ASSERT_AT(37, sizeof(CFeatDef) == 0x64);
#endif
