// CCreatureAction_LeapBack: class body of headers/CCreatureAction_LeapBack.h (complete header there)
class CCreatureAction_LeapBack : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsToFaceTarget() const;
    virtual float GetIsToFaceTargetCone() const;
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();

public:
    CCreatureAction_LeapBack() : CCombatActionBase(50) { }
};

class CCreatureAction_LeapBack:public CCombatActionBase {
public:
 CCreatureAction_LeapBack(CThingCreatureBase& creature,CThingCreatureBase& target):CCombatActionBase(creature,target,50,CSoundPair(0)){}
 virtual CCreatureActionBase* Clone()const;
 virtual bool IsToFaceTarget()const;
 virtual float GetIsToFaceTargetCone()const;
 virtual void Initialise();
};

class CCreatureAction_LeapBack : public CCombatActionBase {
public:
    virtual CCreatureActionBase* Clone() const;                           // slot 11 0x006F8680 ?Clone@CCreatureAction_LeapBack@@UBEPAVCCreatureActionBase@@XZ
    virtual void Initialise();                                            // slot 12 0x008B6550 ?Initialise@CCreatureAction_LeapBack@@UAEXXZ
    virtual bool IsToFaceTarget() const;                                  // slot 73 0x006F58E0 ?IsToFaceTarget@CCreatureAction_LeapBack@@UBE_NXZ
    virtual float GetIsToFaceTargetCone() const;                          // slot 78 0x006F58F0 ?GetIsToFaceTargetCone@CCreatureAction_LeapBack@@UBEMXZ
#ifdef FABLE_RETAIL_CCREATUREACTION_LEAPBACK_INLINE_CTOR
    // Opt-in (agent BEH44, 2026-12-07, row 0x009068A0): no layout change. FableWin.pdb only (one PDB; 0x02B3EB50) ??0CCreatureAction_LeapBack@@QAE@AAVCThingCreatureBase@@0@Z
    // (public; user-declared). Inline: retail expands it in the OnCreate callers (base ctor with priority 50 and a zeroed CSoundPair, then
    // the vtable 0x01263024) and keeps a COMDAT copy at 0x00906A80. Needs engine/CSoundPair.h and engine/CThingCreatureBase.h.
    CCreatureAction_LeapBack(CThingCreatureBase& creature, CThingCreatureBase& target) : CCombatActionBase(creature, target, 50, CSoundPair()) { }
#endif
#ifdef FABLE_RETAIL_CCREATUREACTION_LEAPBACK_CTOR
    // Opt-in (agent BEH45, 2026-12-07, run uCT, row 0x00906A80): declaration only, no layout change. FableWin.pdb only (one PDB; 0x02B3EB50)
    // ??0CCreatureAction_LeapBack@@QAE@AAVCThingCreatureBase@@0@Z: the out-of-line COMDAT copy's own row (the _INLINE_CTOR body, defined there).
    CCreatureAction_LeapBack(CThingCreatureBase& creature, CThingCreatureBase& target);   // 0x00906A80
#endif
public:
};

class CCreatureAction_LeapBack {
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
