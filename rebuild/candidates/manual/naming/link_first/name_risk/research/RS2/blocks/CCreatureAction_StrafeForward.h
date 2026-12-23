// CCreatureAction_StrafeForward: class body of headers/CCreatureAction_StrafeForward.h (complete header there)
class CCreatureAction_StrafeForward : public CCombatActionBase {
// Functions the rows call on this class, as FableWin.pdb declares them.
public:
    CCreatureAction_StrafeForward(CThingCreatureBase &, CThingCreatureBase &);
private:
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsToFaceTarget() const;
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();

public:
    CCreatureAction_StrafeForward();                                   // 0x008BFCE0
};

class CCreatureAction_StrafeForward : public CCombatActionBase {
public:
    virtual CCreatureActionBase* Clone() const;                           // slot 11 0x008C0270 ?Clone@CCreatureAction_StrafeForward@@UBEPAVCCreatureActionBase@@XZ
    virtual void Initialise();                                            // slot 12 0x008BEE60 ?Initialise@CCreatureAction_StrafeForward@@UAEXXZ
    virtual bool IsToFaceTarget() const;                                  // slot 73 0x008BFF70 ?IsToFaceTarget@CCreatureAction_StrafeForward@@UBE_NXZ
#ifdef FABLE_RETAIL_CCREATUREACTION_STRAFEFORWARD_CTOR
    // Opt-in (agent BEH44, 2026-12-07, run uK3, rows 0x00909BA0): declaration only, no layout change. Ego_r.pdb (0x008F7F50) + FableWin.pdb (0x02A03740)
    // ??0CCreatureAction_StrafeForward@@QAE@AAVCThingCreatureBase@@0@Z (public; user-declared in both type records).
    CCreatureAction_StrafeForward(CThingCreatureBase& creature, CThingCreatureBase& target);   // 0x008BFD00
#endif
public:
};

class CCreatureAction_StrafeForward {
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
