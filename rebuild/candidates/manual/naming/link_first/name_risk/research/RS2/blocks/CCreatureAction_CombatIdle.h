// CCreatureAction_CombatIdle: class body of headers/CCreatureAction_CombatIdle.h (complete header there)
class CCreatureAction_CombatIdle : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsToFaceTargetAtStart() const;
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();

public:
#ifdef FABLE_RETAIL_CCREATUREACTION_COMBATIDLE_PROTOTYPE
    CCreatureAction_CombatIdle() : CCombatActionBase(50) { }
#endif
#ifdef FABLE_RETAIL_CCREATUREACTION_COMBATIDLE_MAZE
#ifdef FABLE_RETAIL_WHISPER_POTION_COMBAT_PASS29
    CCreatureAction_CombatIdle(CThingCreatureBase& creature, CThingCreatureBase& target); // 0x00906AC0
#else
#ifdef FABLE_RETAIL_MAZE_DEFENSIVE_MELEE_PASS27
    CCreatureAction_CombatIdle(CThingCreatureBase& creature, CThingCreatureBase& target)
        : CCombatActionBase(creature, target, 50, CSoundPair()) { }
#else
    CCreatureAction_CombatIdle(CThingCreatureBase& creature, CThingCreatureBase& target); // 0x00906AC0
#endif
#endif
#endif
};

class CCreatureAction_CombatIdle : public CCombatActionBase {
public:
    virtual CCreatureActionBase* Clone() const;                           // slot 11 0x006F86E0 ?Clone@CCreatureAction_CombatIdle@@UBEPAVCCreatureActionBase@@XZ
    virtual void Initialise();                                            // slot 12 0x008B6650 ?Initialise@CCreatureAction_CombatIdle@@UAEXXZ
    virtual bool IsToFaceTargetAtStart() const;                           // slot 74 0x006F5940 ?IsToFaceTargetAtStart@CCreatureAction_CombatIdle@@UBE_NXZ
public:
};

class CCreatureAction_CombatIdle {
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
