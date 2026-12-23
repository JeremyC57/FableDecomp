// CCreatureAction_InterruptableFarAttack: class body of headers/CCreatureAction_InterruptableFarAttack.h (complete header there)
class CCreatureAction_InterruptableFarAttack : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise();
    virtual CCreatureActionBase *Clone() const;
    virtual bool IsVitalStrike() const;
    virtual bool IsKnockdownStrike() const;
    virtual bool IsToFaceTargetAtStart() const;

public:
    CCreatureAction_InterruptableFarAttack() : CCombatActionBase(150) { }
};

class CCreatureAction_InterruptableFarAttack : public CCombatActionBase {
public:
    virtual CCreatureActionBase* Clone() const;                           // slot 11 0x006F85E0 ?Clone@CCreatureAction_InterruptableFarAttack@@UBEPAVCCreatureActionBase@@XZ
    virtual void Initialise();                                            // slot 12 0x0087C780 ?Initialise@CCreatureAction_InterruptableFarAttack@@UAEXXZ
    virtual bool IsVitalStrike() const;                                   // slot 18 0x006F5830 ?IsVitalStrike@CCreatureAction_InterruptableFarAttack@@UBE_NXZ
    virtual bool IsKnockdownStrike() const;                               // slot 19 0x006F5840 ?IsKnockdownStrike@CCreatureAction_InterruptableFarAttack@@UBE_NXZ
    virtual bool IsToFaceTargetAtStart() const;                           // slot 74 0x006F5850 ?IsToFaceTargetAtStart@CCreatureAction_InterruptableFarAttack@@UBE_NXZ
#ifdef FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLEFARATTACK_CTOR
    // Opt-in (agent BEH47, 2026-12-07, run uON4): declaration only, no layout change. FableWin.pdb only (one PDB, used as proven)
    // ??0CCreatureAction_InterruptableFarAttack@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z (public; user-declared). The ctor row is ported to this form (agent BEH48, run uAC1).
    CCreatureAction_InterruptableFarAttack(CThingCreatureBase& creature, CThing& target);   // 0x00906B40
#endif
public:
};

class CCreatureAction_InterruptableFarAttack {
public:
    void*         __vftable;                                 // +0x00 vptr, or first dword of a flattened base subobject
    unsigned char _base_0x04[0x80];                          // +0x04 flattened base-class subobject(s)
    unsigned char _pad_0x84[0x24];                           // +0x84
    unsigned char _pad_0xa8[0x14];                           // +0xa8
    unsigned char _pad_0xbc[0x4];                            // +0xbc
    unsigned char _pad_0xc0[0x21];                           // +0xc0
    unsigned char _pad_0xe1[0x3];                            // +0xe1
    unsigned char _pad_0xe4[0x6];                            // +0xe4
    unsigned char _pad_0xea[0x2];                            // +0xea
    unsigned char _pad_0xec[0x4];                            // +0xec
    unsigned char _pad_0xf0[0xc];                            // +0xf0
    unsigned char _pad_0xfc[0x18];                           // +0xfc
};
