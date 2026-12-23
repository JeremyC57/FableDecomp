// CCreatureAction_OnGenerate: class body of headers/CCreatureAction_OnGenerate.h (complete header there)
class CCreatureAction_OnGenerate : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual bool IsToEvadeAllHits() const;
    virtual long GetAnimationTransitionInTime() const;
    virtual bool IsToFaceTargetAtStart() const;
    virtual void Initialise();

public:
    CCreatureAction_OnGenerate(CThingCreatureBase& owner) : CCombatActionBase(owner, 250, GetSoundPair(owner, static_cast<const char*>(0))) { }
};

class CCreatureAction_OnGenerate : public CCombatActionBase {
public:
    virtual long GetAnimationTransitionInTime() const;                    // slot 8 0x0074DC10 ?GetAnimationTransitionInTime@CCreatureAction_OnGenerate@@UBEJXZ
    virtual CCreatureActionBase* Clone() const;                           // slot 11 0x0074DF50 ?Clone@CCreatureAction_OnGenerate@@UBEPAVCCreatureActionBase@@XZ
    virtual void Initialise();                                            // slot 12 0x008B74D0 ?Initialise@CCreatureAction_OnGenerate@@UAEXXZ
    virtual bool IsToEvadeAllHits() const;                                // slot 45 0x0074DC00 ?IsToEvadeAllHits@CCreatureAction_OnGenerate@@UBE_NXZ
    virtual bool IsToFaceTargetAtStart() const;                           // slot 74 0x0074DC20 ?IsToFaceTargetAtStart@CCreatureAction_OnGenerate@@UBE_NXZ
public:
};

class CCreatureAction_OnGenerate {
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
