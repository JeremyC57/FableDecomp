// CCreatureAction_IceTrollIcicleAssaultInto: class body of headers/CCreatureAction_IceTrollIcicleAssaultInto.h (complete header there)
class CCreatureAction_IceTrollIcicleAssaultInto : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
    virtual bool IsStrikeAction() const;

public:
    CCreatureAction_IceTrollIcicleAssaultInto(CThingCreatureBase& creature, CThing& target);   // 0x00962990
};

class CCreatureAction_IceTrollIcicleAssaultInto : public CCombatActionBase {
public:
    virtual CCreatureActionBase* Clone() const;                           // slot 11 0x00962A60 ?Clone@CCreatureAction_IceTrollIcicleAssaultInto@@UBEPAVCCreatureActionBase@@XZ
    virtual void Initialise();                                            // slot 12 0x008C7600 ?Initialise@CCreatureAction_IceTrollIcicleAssaultInto@@UAEXXZ
    virtual bool IsStrikeAction() const;                                  // slot 15 0x009629D0 ?IsStrikeAction@CCreatureAction_IceTrollIcicleAssaultInto@@UBE_NXZ
public:
};

class CCreatureAction_IceTrollIcicleAssaultInto {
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
