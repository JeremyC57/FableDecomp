// Leaf: ??0CSpecialAbilitiesDrainLifeDataDef@@QAE@XZ
// CSpecialAbilitiesDrainLifeDataDef::CSpecialAbilitiesDrainLifeDataDef() -- base CSubDefClassBase() then this class's vtable
// Name fix (NF381): the base at 0x0044C0C0 is CSubDefClassBase (retail RTTI CSpecialAbilitiesDrainLifeDataDef : CSubDefClassBase; ??0CSubDefClassBase@@QAE@XZ in the Ego_r and FableWin definition_manager.obj; was CShoveHaPennyRegionDef, whose own ctor is 0x007D10F0 in tc_tavern_game_shove_ha_penny.obj).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0044C301, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CSubDefClassBase::CSubDefClassBase ; mov dword ptr [esi],offset CSpecialAbilitiesDrainLifeDataDef::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x0044C0C0 runs, then the compiler stores this class's vtable (0x012320DC
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 265
// bodies of this shape.
class CSubDefClassBase { public:
    virtual void v00();
    CSubDefClassBase();                           // 0x0044C0C0
};

class CSpecialAbilitiesDrainLifeDataDef : public CSubDefClassBase { public:
    virtual void v00();                    // this class has its own vtable
    CSpecialAbilitiesDrainLifeDataDef();
};

inline CSpecialAbilitiesDrainLifeDataDef::CSpecialAbilitiesDrainLifeDataDef()
    : CSubDefClassBase()
{
}

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
#pragma inline_depth(0)
void* ReferenceConstructor() { return new CSpecialAbilitiesDrainLifeDataDef(); }
#pragma inline_depth()
}
