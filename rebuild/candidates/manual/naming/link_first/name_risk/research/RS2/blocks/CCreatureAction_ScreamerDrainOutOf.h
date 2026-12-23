// CCreatureAction_ScreamerDrainOutOf: class body of headers/CCreatureAction_ScreamerDrainOutOf.h (complete header there)
class CCreatureAction_ScreamerDrainOutOf : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
    virtual bool IsToFaceTargetAtStart() const;
    virtual bool IsToFaceTarget() const;
    virtual long GetAnimationTransitionInTime() const;

public:
#ifndef FABLE_RETAIL_CCREATUREACTION_SCREAMERDRAINOUTOF_CTORS
    CCreatureAction_ScreamerDrainOutOf() : CCombatActionBase(150) { }
#else
    // NF93 opt-in (round 8, q11261 / q11262 row 0x008B9010 ScreamerDrainAttack::FinishAction): the FableWin.pdb inline ctors
    // ??0CCreatureAction_ScreamerDrainOutOf@@QAE@AAVCThingCreatureBase@@@Z (0x029F4D00) and ...@AAVCThing@@@Z (0x029F4D50) (no Ego_r.pdb or
    // Fable.exe copy: retail expands them at 0x008B9010, base ctor 0x00858030 / 0x00857F30 with priority 150 and a zeroed CSoundPair, then the
    // vtable 0x012620C4 store). Needs FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR / _TARGETCTOR and engine/CSoundPair.h. No layout change.
    // They replace the prototype's default ctor in this mode: its CCombatActionBase(long) exists only in the non-MELEE branch of
    // engine/CCombatActionBase.h, and the TU that needs these ctors uses the MELEE branch.
    CCreatureAction_ScreamerDrainOutOf(CThingCreatureBase& creature) : CCombatActionBase(creature, 150, CSoundPair()) { }
    CCreatureAction_ScreamerDrainOutOf(CThingCreatureBase& creature, CThing& target) : CCombatActionBase(creature, target, 150, CSoundPair()) { }
#endif
};

class CCreatureAction_ScreamerDrainOutOf : public CCombatActionBase {
public:
    virtual long GetAnimationTransitionInTime() const;                    // slot 8 0x006F55C0 ?GetAnimationTransitionInTime@CCreatureAction_ScreamerDrainOutOf@@UBEJXZ
    virtual CCreatureActionBase* Clone() const;                           // slot 11 0x006F82D0 ?Clone@CCreatureAction_ScreamerDrainOutOf@@UBEPAVCCreatureActionBase@@XZ
    virtual void Initialise();                                            // slot 12 0x008B8B00 ?Initialise@CCreatureAction_ScreamerDrainOutOf@@UAEXXZ
    virtual bool IsToFaceTarget() const;                                  // slot 73 0x006F55B0 ?IsToFaceTarget@CCreatureAction_ScreamerDrainOutOf@@UBE_NXZ
    virtual bool IsToFaceTargetAtStart() const;                           // slot 74 0x006F55A0 ?IsToFaceTargetAtStart@CCreatureAction_ScreamerDrainOutOf@@UBE_NXZ
public:
};

class CCreatureAction_ScreamerDrainOutOf {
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
