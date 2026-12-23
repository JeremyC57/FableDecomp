// CCreatureAction_ReleaseStrengthBerserk: class body of headers/CCreatureAction_ReleaseStrengthBerserk.h (complete header there)
class CCreatureAction_ReleaseStrengthBerserk : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
    virtual void PerformAction();
    virtual void FrameUpdate();
    virtual void FinishAction();
    virtual bool IsToCauseRecoil() const;
    virtual bool IsAbleToBeAttacked() const;

public:
    CCreatureAction_ReleaseStrengthBerserk(CThingCreatureBase& creature);   // 0x008E68E0
};

class CCreatureAction_ReleaseStrengthBerserk : public CCombatActionBase {
public:
    virtual void PerformAction();                                         // slot 3 0x008E6DF0 ?PerformAction@CCreatureAction_ReleaseStrengthBerserk@@UAEXXZ
    virtual void FinishAction();                                          // slot 4 0x008E6940 ?FinishAction@CCreatureAction_ReleaseStrengthBerserk@@UAEXXZ
    virtual CCreatureActionBase* Clone() const;                           // slot 11 0x008E6EE0 ?Clone@CCreatureAction_ReleaseStrengthBerserk@@UBEPAVCCreatureActionBase@@XZ
    virtual void Initialise();                                            // slot 12 0x008E6490 ?Initialise@CCreatureAction_ReleaseStrengthBerserk@@UAEXXZ
    virtual bool IsToCauseRecoil() const;                                 // slot 46 0x008E6E00 ?IsToCauseRecoil@CCreatureAction_ReleaseStrengthBerserk@@UBE_NXZ
    virtual bool IsAbleToBeAttacked() const;                              // slot 47 0x008E6E10 ?IsAbleToBeAttacked@CCreatureAction_ReleaseStrengthBerserk@@UBE_NXZ
    virtual void FrameUpdate();                                           // slot 56 0x008E6500 ?FrameUpdate@CCreatureAction_ReleaseStrengthBerserk@@UAEXXZ
public:
};

class CCreatureAction_ReleaseStrengthBerserk {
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
