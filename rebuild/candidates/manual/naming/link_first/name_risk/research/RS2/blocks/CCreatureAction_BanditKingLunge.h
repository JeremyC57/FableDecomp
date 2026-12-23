// CCreatureAction_BanditKingLunge: class body of headers/CCreatureAction_BanditKingLunge.h (complete header there)
class CCreatureAction_BanditKingLunge : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise();
    virtual void PerformAction();
    virtual void FinishAction();
    virtual void OnAnimationLoaded();
    virtual long GetAnimationTransitionInTime() const;
    virtual bool IsKnockdownStrike() const;
    virtual bool IsBlockable() const;
    virtual bool IsToCauseRecoil() const;
    virtual CCreatureActionBase *Clone() const;

public:
    CCreatureAction_BanditKingLunge(CThingCreatureBase& creature, CThing& target);   // 0x009619C0
};

class CCreatureAction_BanditKingLunge : public CCombatActionBase {
public:
    virtual void PerformAction();                                         // slot 3 0x008C8180 ?PerformAction@CCreatureAction_BanditKingLunge@@UAEXXZ
    virtual void FinishAction();                                          // slot 4 0x008C8C30 ?FinishAction@CCreatureAction_BanditKingLunge@@UAEXXZ
    virtual long GetAnimationTransitionInTime() const;                    // slot 8 0x00961A00 ?GetAnimationTransitionInTime@CCreatureAction_BanditKingLunge@@UBEJXZ
    virtual CCreatureActionBase* Clone() const;                           // slot 11 0x00961A70 ?Clone@CCreatureAction_BanditKingLunge@@UBEPAVCCreatureActionBase@@XZ
    virtual void Initialise();                                            // slot 12 0x008C7F00 ?Initialise@CCreatureAction_BanditKingLunge@@UAEXXZ
    virtual bool IsKnockdownStrike() const;                               // slot 19 0x00961A10 ?IsKnockdownStrike@CCreatureAction_BanditKingLunge@@UBE_NXZ
    virtual bool IsBlockable() const;                                     // slot 29 0x00961A20 ?IsBlockable@CCreatureAction_BanditKingLunge@@UBE_NXZ
    virtual bool IsToCauseRecoil() const;                                 // slot 46 0x00961A30 ?IsToCauseRecoil@CCreatureAction_BanditKingLunge@@UBE_NXZ
    virtual void OnAnimationLoaded();                                     // slot 68 0x008C7F40 ?OnAnimationLoaded@CCreatureAction_BanditKingLunge@@UAEXXZ
public:
};

class CCreatureAction_BanditKingLunge {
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
