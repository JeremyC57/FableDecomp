// CTCTrophy: class body of headers/CTCTrophy.h (complete header there)
class CTCTrophy : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCTrophy();
    virtual void OnCreate();
    virtual void FrameUpdate();
    virtual void GlobalUpdate(bool);
    virtual bool HasFrameUpdate() const;
    virtual void OnSerialise(CPersistContext &, bool);
    virtual bool IsComponentSerialisable() const;

public:
#ifdef FABLE_RETAIL_CONTEXTSENSITIVEITEM_QUERY_PASS28
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType() { return TCI_TROPHY; }
#endif
#ifdef FABLE_RETAIL_WALLMOUNT_PERFORM_PASS30
    // FableWin 0x01DD4610 reads Mountable; retail expands it at 0x00848176.
    bool IsMountable() const { return Mountable; }
#endif
    CTCTrophy(CThing&);                                                  // 0x006DDAE0
    static CTCBase* __fastcall Alloc(CThing&);
    void OnShowTrophyInitialise(CThing&);                                // 0x006DE8B0
    void OnShowTrophyPerformAction(CThing&);                             // 0x006DE8C0
    void OnShowTrophyFinishAction(CThing&);
    void OnTrophyUseAction(CThingCreatureBase&);
    void EndMinigame();                                                  // 0x006DDA50
#ifdef FABLE_RETAIL_CTCTROPHY_INSTRUCTIONSTEXT_CONST
// Opt-in (kit P4B_EP6): Ego_d.pdb PUB32 ?InstructionsText@CTCTrophy@@0QBVCCharString@@B (one PDB): a private static const array;
// Ego_r / FableWin both name `dynamic initializer for 'CTCTrophy::InstructionsText'` (tc_trophy.obj). Every other includer keeps the
// default declaration below.
private:
    static const CCharString InstructionsText[];                         // 0x013BAB84
#else
    static CCharString InstructionsText[];                               // 0x013BAB84
#endif
private:
    void SendPauseEvent(bool);                                           // 0x006DD760
    void StartDialogBox(CWideString, unsigned long, CWideString, CWideString, CWideString);   // 0x006DD7E0
    void GameDebugText(const CCharString&, float);
    unsigned long PlaySoundW(const CCharString&);                        // 0x006DDCD0
    void StartMinigame();                                                // 0x006DE080
    void TerminateMinigame();                                            // 0x006DE280
    void UpdateGainedWitnessSounds();                                    // 0x006DEE80
public:
    CDefPointer<const CTrophyDef> PDef;                                  // +0x0c
    long  NonMinigameDeedHandle;                                         // +0x10
    bool  MinigameInProgress;                                            // +0x14
    long  BestWitnessesAheadToDate;                                      // +0x18
    long  MinigameInitialFramesLeft;                                     // +0x1c
    long  MinigameCurrentFramesLeft;                                     // +0x20
    long  MinigameStartingWitnessCount;                                  // +0x24
    long  NumberOfWitnessesLeft;                                         // +0x28
    long  PendingGainedWitnessSounds;                                    // +0x2c
    long  FrameForNextGainedWitnessSound;                                // +0x30
    std::list<CIntelligentPointer<CThingAICreature> > AvailableWitnesses;   // +0x34
    std::list<CIntelligentPointer<CThingAICreature> > WitnessesAchieved;    // +0x38
    bool  WaitingForConfirmation;                                        // +0x3c
    bool  WaitingForScore;                                               // +0x3d
    bool  WaitingForTerminate;                                           // +0x3e
    bool  WaitingForNextInstructionsPage;                                // +0x3f
    bool  IsGlobalTC;                                                    // +0x40
    long  CurrentInstructionsPage;                                       // +0x44
    bool  Mountable;                                                     // +0x48
#ifdef FABLE_RETAIL_CTCTROPHY_ISMINIGAMEINPROGRESS
public:
    // Opt-in (wfE11, row 0x004A3740 CWorld::UpdateRegionLoad): FableWin.pdb ?IsMiniGameInProgress@CTCTrophy@@QBE_NXZ, inline in retail
    // (`mov al,[ecx+14h]` = MinigameInProgress in place, 0x004A3F8D). Body only: no layout change.
    bool IsMiniGameInProgress() const { return MinigameInProgress; }
#endif // FABLE_RETAIL_CTCTROPHY_ISMINIGAMEINPROGRESS
};
