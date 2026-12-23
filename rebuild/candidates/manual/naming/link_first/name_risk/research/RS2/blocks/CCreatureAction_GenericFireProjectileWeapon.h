// CCreatureAction_GenericFireProjectileWeapon: class body of headers/CCreatureAction_GenericFireProjectileWeapon.h (complete header there)
class CCreatureAction_GenericFireProjectileWeapon : public CCombatActionBase {
// Functions the rows call on this class, as FableWin.pdb declares them.
public:
    CCreatureAction_GenericFireProjectileWeapon(CThingCreatureBase &, CThingCreatureBase &);
private:
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsToFaceTarget() const;
    virtual float GetIsToFaceTargetCone() const;
    virtual void PerformAction();
    virtual void FinishAction();
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();

public:
    CCreatureAction_GenericFireProjectileWeapon();                                   // 0x008BFA40
};

class CCreatureAction_GenericFireProjectileWeapon : public CCombatActionBase {
public:
    CCreatureAction_GenericFireProjectileWeapon(CThingCreatureBase& creature, CThingCreatureBase& target);
    virtual void Initialise();
    virtual void PerformAction();                                        // slot 3 0x008BF280
    virtual void FinishAction();                                         // slot 4 0x008BF500
};

class CCreatureAction_GenericFireProjectileWeapon : public CCombatActionBase {
public:
    virtual void PerformAction();                                         // slot 3 0x008BF280 ?PerformAction@CCreatureAction_GenericFireProjectileWeapon@@UAEXXZ
    virtual void FinishAction();                                          // slot 4 0x008BF500 ?FinishAction@CCreatureAction_GenericFireProjectileWeapon@@UAEXXZ
    virtual CCreatureActionBase* Clone() const;                           // slot 11 0x008C0180 ?Clone@CCreatureAction_GenericFireProjectileWeapon@@UBEPAVCCreatureActionBase@@XZ
    virtual void Initialise();                                            // slot 12 0x008BED40 ?Initialise@CCreatureAction_GenericFireProjectileWeapon@@UAEXXZ
    virtual bool IsToFaceTarget() const;                                  // slot 73 0x006F5AE0 ?IsToFaceTarget@CCreatureAction_GenericFireProjectileWeapon@@UBE_NXZ
    virtual float GetIsToFaceTargetCone() const;                          // slot 78 0x006F5AF0 ?GetIsToFaceTargetCone@CCreatureAction_GenericFireProjectileWeapon@@UBEMXZ
public:
};

class CCreatureAction_GenericFireProjectileWeapon {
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
