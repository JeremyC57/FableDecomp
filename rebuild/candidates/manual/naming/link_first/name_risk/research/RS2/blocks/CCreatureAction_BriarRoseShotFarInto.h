// CCreatureAction_BriarRoseShotFarInto: class body of headers/CCreatureAction_BriarRoseShotFarInto.h (complete header there)
class CCreatureAction_BriarRoseShotFarInto : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual bool IsToFaceTarget() const;
    virtual void FinishAction();

public:
#ifdef FABLE_RETAIL_CCREATUREACTION_BRIARROSESHOTFARINTO_CTOR
    // NF137 opt-in (2026-11-20, q5021, row 0x00956FE0): the two-creature constructor 0x00957170, Ego_r.pdb 0x0097BE30 + FableWin.pdb 0x02C02D20
    // ??0CCreatureAction_BriarRoseShotFarInto@@QAE@AAVCThingCreatureBase@@0@Z. A declaration only: no layout change.
    CCreatureAction_BriarRoseShotFarInto(CThingCreatureBase& creature, CThingCreatureBase& enemy);   // 0x00957170
#endif
};

class CCreatureAction_BriarRoseShotFarInto : public CCombatActionBase {
public:
    virtual void FinishAction();                                          // slot 4 0x008C2C50 ?FinishAction@CCreatureAction_BriarRoseShotFarInto@@UAEXXZ
    virtual CCreatureActionBase* Clone() const;                           // slot 11 0x009573A0 ?Clone@CCreatureAction_BriarRoseShotFarInto@@UBEPAVCCreatureActionBase@@XZ
    virtual bool IsToFaceTarget() const;                                  // slot 73 0x009571F0 ?IsToFaceTarget@CCreatureAction_BriarRoseShotFarInto@@UBE_NXZ
public:
};

class CCreatureAction_BriarRoseShotFarInto {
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
