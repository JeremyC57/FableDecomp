// CCreatureAction_StrafeBackward: class body of headers/CCreatureAction_StrafeBackward.h (complete header there)
class CCreatureAction_StrafeBackward : public CCombatActionBase {
// Functions the rows call on this class, as FableWin.pdb declares them.
public:
    CCreatureAction_StrafeBackward(CThingCreatureBase &, CThingCreatureBase &);
private:
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsToFaceTarget() const;
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();

public:
    CCreatureAction_StrafeBackward();                                   // 0x008BFD40
};

class CCreatureAction_StrafeBackward : public CCombatActionBase {
public:
    virtual CCreatureActionBase* Clone() const;                           // slot 11 0x008C02A0 ?Clone@CCreatureAction_StrafeBackward@@UBEPAVCCreatureActionBase@@XZ
    virtual void Initialise();                                            // slot 12 0x008BEEA0 ?Initialise@CCreatureAction_StrafeBackward@@UAEXXZ
    virtual bool IsToFaceTarget() const;                                  // slot 73 0x008BFF80 ?IsToFaceTarget@CCreatureAction_StrafeBackward@@UBE_NXZ
#ifdef FABLE_RETAIL_CCREATUREACTION_STRAFEBACKWARD_CTOR
    // Opt-in (agent BEH44, 2026-12-07, run uK3, rows 0x009064B0 / 0x00909BA0): declaration only, no layout change. Ego_r.pdb (0x008F7FB0) + FableWin.pdb (0x02A03840)
    // ??0CCreatureAction_StrafeBackward@@QAE@AAVCThingCreatureBase@@0@Z (public; user-declared in both type records).
    CCreatureAction_StrafeBackward(CThingCreatureBase& creature, CThingCreatureBase& target);   // 0x008BFD60
#endif
public:
};

class CCreatureAction_StrafeBackward {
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
