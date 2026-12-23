// CTCTurncoatSpell: class body of headers/CTCTurncoatSpell.h (complete header there)
class CTCTurncoatSpell : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCTurncoatSpell();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnKill();
    virtual void OnRemove();

public:
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_TURNCOAT_SPELL; }
    static CTCBase* __fastcall Alloc(CThing&);
    CTCTurncoatSpell(CThing&);                                           // 0x007C6760
    void SetAICast(long);                                                // 0x007C66E0
    void SetPTarget(CThingCreatureBase*);                                // 0x007C6940
    void CancelMove();                                                   // 0x007C6A40
private:
    void StartTurncoatingEffects();                                      // 0x007C6AA0
    void StopTurncoatingEffects();                                       // 0x007C6DA0
    void FinalCleanup();                                                 // 0x007C7560
    CWillButtonHelperTimer Timer;                                        // +0x0c
    CDefPointer<const CSpecialAbilitiesTurncoatSpellDef> PDef;           // +0x40
    CIntelligentPointer<CThingCreatureBase> PTarget;                     // +0x44
    long LevelOfSpell;                                                   // +0x4c
    unsigned long LoopingSound;                                          // +0x50
    CIntelligentPointer<CThing> PItemRemoved;                            // +0x54
    float PerFrameStaminaModify;                                         // +0x5c
    float AccModifyStamina;                                              // +0x60
    long StaminaModify;                                                  // +0x64
    float PerFrameResistanceModify;                                      // +0x68
    float AccModifyResistance;                                           // +0x6c
    long ResistanceModify;                                               // +0x70
    CIntelligentPointer<CThing> TurncoatingEffectOnMe;                   // +0x74
    CIntelligentPointer<CThing> TurncoatingEffectOnTarget;               // +0x7c
    CIntelligentPointer<CThing> TurncoatingEffectOnMeOutOfRange;         // +0x84
    bool InRange;                                                        // +0x8c
    long CurXPFrameCounter;                                              // +0x90
    long XPFrameCounter;                                                 // +0x94
};

class CTCTurncoatSpell {
public:
#ifndef FABLE_RETAIL_CTCTURNCOATSPELL_VSLOTS
    void*            __vftable;                              // +0x00 vptr, or first dword of a flattened base subobject
#endif
    unsigned char    _pad_0x04[0x4];                         // +0x04
    unsigned char    _pad_0x08[0x4];                         // +0x08
    unsigned char    Timer[0x34];                            // +0x0c CWillButtonHelperTimer
    CDefPointeeBase* PDef_Object;                            // +0x40 CDefPointer<CSpecialAbilitiesTurncoatSpellDef_const_>::Object
    unsigned char    PTarget[0x8];                           // +0x44 CIntelligentPointer<CThingCreatureBase>
    long             LevelOfSpell;                           // +0x4c
    unsigned long    LoopingSound;                           // +0x50
    unsigned char    PItemRemoved[0x8];                      // +0x54 CIntelligentPointer<CThing>
    float            PerFrameStaminaModify;                  // +0x5c
    float            AccModifyStamina;                       // +0x60
    long             StaminaModify;                          // +0x64
    float            PerFrameResistanceModify;               // +0x68
    float            AccModifyResistance;                    // +0x6c
    long             ResistanceModify;                       // +0x70
    unsigned char    TurncoatingEffectOnMe[0x8];             // +0x74 CIntelligentPointer<CThing>
    unsigned char    TurncoatingEffectOnTarget[0x8];         // +0x7c CIntelligentPointer<CThing>
    unsigned char    TurncoatingEffectOnMeOutOfRange[0x8];   // +0x84 CIntelligentPointer<CThing>
    bool             InRange;                                // +0x8c
    unsigned char    _pad_0x8d[0x3];                         // +0x8d
    long             CurXPFrameCounter;                      // +0x90
    long             XPFrameCounter;                         // +0x94
#ifdef FABLE_RETAIL_CTCTURNCOATSPELL_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals missing from this declaration, declaration only (no layout change).
    // Slots: the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots; spellings: Ego_r / FableWin name sets.
public:
    virtual bool HasFrameUpdate() const;  // slot 8, 0x007C77C0
public:
#endif
};
