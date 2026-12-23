// CCreatureAction_CombatBoast: class body of headers/CCreatureAction_CombatBoast.h (complete header there)
class CCreatureAction_CombatBoast : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsToFaceTargetAtStart() const;
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();

public:
#ifdef FABLE_RETAIL_CCREATUREACTION_COMBATBOAST_PROTOTYPE
    CCreatureAction_CombatBoast() : CCombatActionBase(50) { }
#endif
#ifdef FABLE_RETAIL_CCREATUREACTION_COMBATBOAST_MAZE
    CCreatureAction_CombatBoast(CThingCreatureBase& creature, CThingCreatureBase& target); // 0x00906B00
#endif
};

class CCreatureAction_CombatBoast : public CCombatActionBase {
public:
    virtual CCreatureActionBase* Clone() const;                           // slot 11 0x006F8710 ?Clone@CCreatureAction_CombatBoast@@UBEPAVCCreatureActionBase@@XZ
    virtual void Initialise();                                            // slot 12 0x008B6E60 ?Initialise@CCreatureAction_CombatBoast@@UAEXXZ
    virtual bool IsToFaceTargetAtStart() const;                           // slot 74 0x006F5970 ?IsToFaceTargetAtStart@CCreatureAction_CombatBoast@@UBE_NXZ
#ifdef FABLE_RETAIL_CCREATUREACTION_COMBATBOAST_INLINE_CTOR
    // Opt-in (agent BEH44, 2026-12-07, rows 0x009069E0 / 0x0090A0B0): no layout change. Ego_r.pdb (0x0092D6C0) + FableWin.pdb (0x02B3F890)
    // ??0CCreatureAction_CombatBoast@@QAE@AAVCThingCreatureBase@@0@Z (public; user-declared). Inline: retail expands it in the OnCreate callers (base ctor
    // with priority 50 and a zeroed CSoundPair, then the vtable 0x012633FC) and keeps the COMDAT copy 0x00906B00. Needs engine/CSoundPair.h.
    CCreatureAction_CombatBoast(CThingCreatureBase& creature, CThingCreatureBase& target) : CCombatActionBase(creature, target, 50, CSoundPair()) { }
#endif
public:
};

class CCreatureAction_CombatBoast {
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
