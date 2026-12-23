// CCreatureAction_SummonerStrike: class body of headers/CCreatureAction_SummonerStrike.h (complete header there)
class CCreatureAction_SummonerStrike : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
    virtual bool IsKnockdownStrike() const;
    virtual bool IsPartOfComboChain() const;
    virtual bool IsToFaceTargetAtStart() const;

public:
    CCreatureAction_SummonerStrike() : CCombatActionBase(150) { }
};

class CCreatureAction_SummonerStrike : public CCombatActionBase {
public:
    virtual CCreatureActionBase* Clone() const;                           // slot 11 0x006F8A40 ?Clone@CCreatureAction_SummonerStrike@@UBEPAVCCreatureActionBase@@XZ
    virtual void Initialise();                                            // slot 12 0x008CAC80 ?Initialise@CCreatureAction_SummonerStrike@@UAEXXZ
    virtual bool IsPartOfComboChain() const;                              // slot 16 0x006F5BC0 ?IsPartOfComboChain@CCreatureAction_SummonerStrike@@UBE_NXZ
    virtual bool IsKnockdownStrike() const;                               // slot 19 0x006F5BB0 ?IsKnockdownStrike@CCreatureAction_SummonerStrike@@UBE_NXZ
    virtual bool IsToFaceTargetAtStart() const;                           // slot 74 0x006F5BD0 ?IsToFaceTargetAtStart@CCreatureAction_SummonerStrike@@UBE_NXZ
public:
};

class CCreatureAction_SummonerStrike {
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
