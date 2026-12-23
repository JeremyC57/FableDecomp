// CCreatureAction_ScreamerDrainAttack: class body of headers/CCreatureAction_ScreamerDrainAttack.h (complete header there)
class CCreatureAction_ScreamerDrainAttack : public CCreatureAction_CastWillDrainLifeSpell {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
    virtual void FinishAction();
    virtual bool IsToFaceTargetAtStart() const;
    virtual bool IsToFaceTarget() const;
    virtual long GetAnimationTransitionInTime() const;

public:
    CCreatureAction_ScreamerDrainAttack() { }
};

class CCreatureAction_ScreamerDrainAttack {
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
    unsigned char _pad_0xfc[0x20];                           // +0xfc
};
