// CCreatureAction_GenericAimProjectileWeapon: class body of headers/CCreatureAction_GenericAimProjectileWeapon.h (complete header there)
class CCreatureAction_GenericAimProjectileWeapon : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsToFaceTarget() const;
    virtual float GetIsToFaceTargetCone() const;
    virtual void OnAnimationLoaded();
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();

public:
    CCreatureAction_GenericAimProjectileWeapon();                                   // 0x008BFB00
};

class CCreatureAction_GenericAimProjectileWeapon : public CCombatActionBase {
public:
    virtual CCreatureActionBase* Clone() const;                           // slot 11 0x008C0120 ?Clone@CCreatureAction_GenericAimProjectileWeapon@@UBEPAVCCreatureActionBase@@XZ
    virtual void Initialise();                                            // slot 12 0x008BF740 ?Initialise@CCreatureAction_GenericAimProjectileWeapon@@UAEXXZ
    virtual void OnAnimationLoaded();                                     // slot 68 0x008BEDC0 ?OnAnimationLoaded@CCreatureAction_GenericAimProjectileWeapon@@UAEXXZ
    virtual bool IsToFaceTarget() const;                                  // slot 73 0x006F5AA0 ?IsToFaceTarget@CCreatureAction_GenericAimProjectileWeapon@@UBE_NXZ
    virtual float GetIsToFaceTargetCone() const;                          // slot 78 0x006F5AB0 ?GetIsToFaceTargetCone@CCreatureAction_GenericAimProjectileWeapon@@UBEMXZ
public:
};

class CCreatureAction_GenericAimProjectileWeapon {
public:
    void*         __vftable;                                 // +0x00 vptr, or first dword of a flattened base subobject
    unsigned char _pad_0x04[0xc];                            // +0x04
    long          f10;                                       // +0x10 retail-only long (previous header)
    unsigned char _pad_0x14[0x70];                           // +0x14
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
