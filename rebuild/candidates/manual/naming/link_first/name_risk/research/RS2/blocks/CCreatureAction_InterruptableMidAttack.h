// CCreatureAction_InterruptableMidAttack: class body of headers/CCreatureAction_InterruptableMidAttack.h (complete header there)
class CCreatureAction_InterruptableMidAttack : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
    virtual void FrameUpdate();
    virtual bool IsToFaceTargetAtStart() const;
    virtual bool IsPartOfComboChain() const;

public:
#ifdef FABLE_RETAIL_VERSUS_ENEMY_ACTIONS_PASS29
    CCreatureAction_InterruptableMidAttack(CThingCreatureBase&,CThing&);
private:
#else
    CCreatureAction_InterruptableMidAttack() : CCombatActionBase(150) { }
#endif
    long InterruptTime;
};

class CCreatureAction_InterruptableMidAttack : public CCombatActionBase {
public:
    virtual CCreatureActionBase* Clone() const;                           // slot 11 0x006F8640 ?Clone@CCreatureAction_InterruptableMidAttack@@UBEPAVCCreatureActionBase@@XZ
    virtual void Initialise();                                            // slot 12 0x0087C800 ?Initialise@CCreatureAction_InterruptableMidAttack@@UAEXXZ
    virtual bool IsPartOfComboChain() const;                              // slot 16 0x006F58B0 ?IsPartOfComboChain@CCreatureAction_InterruptableMidAttack@@UBE_NXZ
    virtual void FrameUpdate();                                           // slot 56 0x0087C840 ?FrameUpdate@CCreatureAction_InterruptableMidAttack@@UAEXXZ
    virtual bool IsToFaceTargetAtStart() const;                           // slot 74 0x006F58A0 ?IsToFaceTargetAtStart@CCreatureAction_InterruptableMidAttack@@UBE_NXZ
#ifdef FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLEMIDATTACK_INLINE_CTOR
    // Opt-in (agent BEH44, 2026-12-07, rows 0x009066C0 / 0x00909CB0): no layout change. Ego_r.pdb (0x008EB600) + FableWin.pdb (0x02A9AFF0)
    // ??0CCreatureAction_InterruptableMidAttack@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z (public; user-declared). Inline: retail expands it in the OnCreate
    // callers (base ctor with priority 150 and a zeroed CSoundPair, then the vtable 0x01262EDC; InterruptTime is left unset) and keeps the COMDAT copy
    // 0x008AE160. Needs engine/CSoundPair.h.
    CCreatureAction_InterruptableMidAttack(CThingCreatureBase& creature, CThing& target) : CCombatActionBase(creature, target, 150, CSoundPair()) { }
#endif
public:
    long          InterruptTime;                             // +0x114
};

class CCreatureAction_InterruptableMidAttack {
public:
    void*         __vftable;                                 // +0x00 vptr, or first dword of a flattened base subobject
    unsigned char _pad_0x04[0x4];                            // +0x04
    unsigned char _pad_0x08[0x4];                            // +0x08
    unsigned char _pad_0x0c[0x4];                            // +0x0c
    unsigned char _pad_0x10[0x4];                            // +0x10
    unsigned char _pad_0x14[0x4];                            // +0x14
    unsigned char _pad_0x18[0x4];                            // +0x18
    unsigned char _pad_0x1c[0x4];                            // +0x1c
    unsigned char _pad_0x20[0x4];                            // +0x20
    unsigned char _pad_0x24[0x4];                            // +0x24
    unsigned char _pad_0x28[0x4];                            // +0x28
    unsigned char _pad_0x2c[0x4];                            // +0x2c
    unsigned char _pad_0x30[0x4];                            // +0x30
    unsigned char _pad_0x34[0x4];                            // +0x34
    unsigned char _pad_0x38[0x4];                            // +0x38
    unsigned char _pad_0x3c[0x4];                            // +0x3c
    unsigned char _pad_0x40[0x4];                            // +0x40
    unsigned char _pad_0x44[0x4];                            // +0x44
    unsigned char _pad_0x48[0x4];                            // +0x48
    unsigned char _pad_0x4c[0x4];                            // +0x4c
    unsigned char _pad_0x50[0x4];                            // +0x50
    unsigned char _pad_0x54[0x4];                            // +0x54
    unsigned char _pad_0x58[0x4];                            // +0x58
    unsigned char _pad_0x5c[0x4];                            // +0x5c
    unsigned char _pad_0x60[0x4];                            // +0x60
    unsigned char _pad_0x64[0x4];                            // +0x64
    unsigned char _pad_0x68[0x4];                            // +0x68
    unsigned char _pad_0x6c[0x4];                            // +0x6c
    unsigned char _pad_0x70[0x4];                            // +0x70
    unsigned char _pad_0x74[0x4];                            // +0x74
    unsigned char _pad_0x78[0x4];                            // +0x78
    unsigned char _pad_0x7c[0x4];                            // +0x7c
    unsigned char _pad_0x80[0x4];                            // +0x80
    unsigned char _pad_0x84[0x24];                           // +0x84
    unsigned char _pad_0xa8[0x4];                            // +0xa8
    unsigned char _pad_0xac[0x4];                            // +0xac
    unsigned char _pad_0xb0[0x4];                            // +0xb0
    unsigned char _pad_0xb4[0x4];                            // +0xb4
    unsigned char _pad_0xb8[0x4];                            // +0xb8
    unsigned char _pad_0xbc[0x4];                            // +0xbc
    unsigned char _pad_0xc0[0x4];                            // +0xc0
    unsigned char _pad_0xc4[0x4];                            // +0xc4
    unsigned char _pad_0xc8[0x4];                            // +0xc8
    unsigned char _pad_0xcc[0x4];                            // +0xcc
    unsigned char _pad_0xd0[0x4];                            // +0xd0
    unsigned char _pad_0xd4[0x4];                            // +0xd4
    unsigned char _pad_0xd8[0x4];                            // +0xd8
    unsigned char _pad_0xdc[0x4];                            // +0xdc
    unsigned char _pad_0xe0[0x1];                            // +0xe0
    unsigned char _pad_0xe1[0x3];                            // +0xe1
    unsigned char _pad_0xe4[0x4];                            // +0xe4
    unsigned char _pad_0xe8[0x2];                            // +0xe8
    unsigned char _pad_0xea[0x2];                            // +0xea
    unsigned char _pad_0xec[0x4];                            // +0xec
    unsigned char _pad_0xf0[0xc];                            // +0xf0
    unsigned char _pad_0xfc[0x4];                            // +0xfc
    unsigned char _pad_0x100[0x4];                           // +0x100
    unsigned char _pad_0x104[0x4];                           // +0x104
    unsigned char _pad_0x108[0x4];                           // +0x108
    unsigned char _pad_0x10c[0x4];                           // +0x10c
    unsigned char _pad_0x110[0x4];                           // +0x110
    long          InterruptTime;                             // +0x114
};
