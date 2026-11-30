// CCombatAbilityAttackBase::CCombatAbilityAttackBase(ECombatAbilityInterfaceType interfaceType) -- def base, this class's vtable, then the embedded melee-attack data built for the interface type
// Leaf: ??0CCombatAbilityAttackBase@@QAE@W4ECombatAbilityInterfaceType@@@Z
// Naming (NF536, 2026-11-30): Ego_r.pdb / FableWin.pdb ??0CCombatAbilityAttackBase@@QAE@W4ECombatAbilityInterfaceType@@@Z: the argument is the enum
//   ECombatAbilityInterfaceType (forward-declared, as the engine headers do); no engine header declares this constructor, so the row-local model is
//   respelled (NF533-1: a parameter type). The member constructor 0x0044C47B keeps its landed spelling. Was self ??0CCombatAbilityAttackBase@@QAE@J@Z.
// Name fix (NF381): the base at 0x0044C0C0 is CSubDefClassBase (retail RTTI CCombatAbilityAttackBase : CSubDefClassBase; ??0CSubDefClassBase@@QAE@XZ in the Ego_r and FableWin definition_manager.obj; was CShoveHaPennyRegionDef, whose own ctor is 0x007D10F0 in tc_tavern_game_shove_ha_penny.obj).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0044C503, length 32 bytes.
// Leaf: ??0CCombatAbilityAttackBase
// Callees: the def-class base constructor @ 0x0044C0C0 (??0CSubDefClassBase@@QAE@XZ: Ego_r / FableWin
// definition_manager.obj; retail has no ICF, so the address carries that one name), CCombatAbilityMeleeAttackData::CCombatAbilityMeleeAttackData(long) @ 0x0044C47B (landed).
// Vtable 0x012324D4 = CCombatAbilityAttackBase (rtti-vtables.tsv).
// Label correction: the manifest's "CIntelligentPointer<const CThing>::CIntelligentPointer" is propagated. The
// callers 0x0044C535 / 0x0044C54D / 0x0044C565 are the derived attack-def constructors passing interface types
// 5, 6, 7; Ego_r.pdb CCombatAbilityAttackBase : CDefClassBase holds CombatAbility (CCombatAbilityMeleeAttackData)
// at +0x28 -- the same model as the landed scalar deleting destructor 0x0044FCD7.
// Shape: size-optimised module (`push dword ptr [esp+8]` pass-through): `#pragma optimize("s", on)`. Base call,
// the argument push, the member's `lea`, the vtable store, then the member constructor.
#pragma optimize("s", on)
class CSubDefClassBase { public:                // the def-class base subobject (0x28 bytes: CResource .. CDefClassBase)
    virtual void v00();
    unsigned char _body[0x24];                 // +0x04 .. +0x28
    CSubDefClassBase();                  // 0x0044C0C0
};

class CCombatAbilityData { public:                    // vtable 0x01232484, 0x18 bytes
    virtual void v00();
    long  PercentageChance;                    // +0x04
    float SecondsDuration;                     // +0x08
    float SecondsToWaitBeforeRepeat;           // +0x0c
    long  Anim;                                // +0x10 CDefString
    long  InterfaceType;                       // +0x14 ECombatAbilityInterfaceType
};

class CCombatAbilityMeleeAttackData : public CCombatAbilityData { public:   // vtable 0x01232498
    bool  Blockable;                           // +0x18
    bool  Knockdown;                           // +0x19
    float Damage;                              // +0x1c
    CCombatAbilityMeleeAttackData(long interfaceType);        // 0x0044C47B
};

enum ECombatAbilityInterfaceType;
class CCombatAbilityAttackBase : public CSubDefClassBase { public:   // vtable 0x012324D4
    CCombatAbilityMeleeAttackData CombatAbility;              // +0x28
    virtual void v00();
    CCombatAbilityAttackBase(ECombatAbilityInterfaceType interfaceType);
};

CCombatAbilityAttackBase::CCombatAbilityAttackBase(ECombatAbilityInterfaceType interfaceType)
    : CombatAbility(interfaceType)
{
}