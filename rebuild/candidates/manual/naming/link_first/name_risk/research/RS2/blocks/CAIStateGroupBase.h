// CAIStateGroupBase: class body of headers/CAIStateGroupBase.h (complete header there)
class CAIStateGroupBase : public CBaseClass {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise(CAIBrain &, CThingAICreature &, long, EScriptAIPriority, const CCharString &);
    virtual void OnActivate();
    virtual bool InitCreaturePosition();
    virtual bool AllowPriorityOverlap();
    virtual bool IsStillValid() const;
    virtual const CCharString *GetDebugText() const;
    virtual bool IsTimingCritical() const;
    virtual EAIStateGroupType GetStateGroupType() const;
protected:
    virtual void Cleanup();
    virtual void OnReplace();
    virtual bool IsRunnable();
    virtual void Update() = 0;
    virtual void InitStateGroup(const CWorld &, CThingAICreature &);

public:
#ifdef FABLE_RETAIL_CAIBRAIN_INITGROUPS_PASS26
    long GetPriority() const { return Priority; }
#endif
    CAIStateGroupBase();                                                 // 0x008FD255 ??0CAIStateGroupBase@@QAE@XZ
#ifdef FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
protected:
#ifdef FABLE_RETAIL_CAISTATEGROUPBASE_WAITMESSAGE
    template<class Filter> EAIActionReturn AIAction_WaitForMessageCallback(EAIActionRepeat,const Filter&,const CMessageEvent**);
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUPBASE_WAITFORMESSAGE
    // Opt-in (row 0x0097D360): Ego_r.pdb 0x00848110 / FableWin.pdb 0x02893350, protected, out of line in retail. Declaration only.
    EAIActionReturn AIAction_WaitForMessage(EMessageEventType type, const CThingCreatureBase* originator, long timeout);   // 0x0097D360
#endif

#ifdef FABLE_RETAIL_APPRENTICE_PRACTICE_PASS29
protected: void CreateItem(const CCharString&, const CCharString&);
    void DestroyItem(const CCharString&);
#endif
#ifdef FABLE_RETAIL_MOVETOTHINGPROXIMITY_PASS29
    void SetThingToNotAvoid(const CThing*);
    void SetProximityForDirectApproach(float);
#endif
    bool IsStopping() const;                                             // 0x008FD010 ?IsStopping@CAIStateGroupBase@@IBE_NXZ
#ifdef FABLE_RETAIL_CAISTATEGROUPBASE_SETPUSHABLEBYHERO
    // Nested opt-in (wf5 row 0x009692C0 CAIStateGroup_TavernKeeper::ReceivePayment): Ego_r.pdb / FableWin.pdb
    // ?SetPushableByHero@CAIStateGroupBase@@IAEX_N@Z (protected), out of line in retail.
    void SetPushableByHero(bool pushable);                               // 0x0097E330
#endif
    unsigned long* GetPWorldSeed() const;                                // 0x008FCFD0 ?GetPWorldSeed@CAIStateGroupBase@@IBEPAKXZ (chunk 751)
#ifdef FABLE_RETAIL_CAISTATEGROUPBASE_PEEKPLAYERMANAGER
    // agentC29 (row 0x00944940 CAIStateGroup_WorkSawingWood::Update): Ego_r.pdb / FableWin.pdb ?PeekPlayerManager@CAIStateGroupBase@@IBEABVCPlayerManager@@XZ
    // (protected), out of line in retail at 0x008FCF80 (landed; call at 0x00944A94). Declaration only.
    const CPlayerManager& PeekPlayerManager() const;                     // 0x008FCF80
#endif
    // Chunk 754 (row 0x00945BD0 CAIStateGroup_SitForMeal::Update): Ego_r.pdb ?AIAction_DoNothing@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@XZ
    // (protected; retail 0x0097E200).
#ifdef FABLE_RETAIL_CAISTATEGROUPBASE_MEALACTIONS
    // Both PDBs; FableWin02bb2d10 calls these original protected functions.
    EAIActionReturn AIAction_MoveToPos(EAIActionRepeat,C3DVector,bool&,EMovementType,bool,bool,const CThing*,bool,float);
    EAIActionReturn AIAction_LookAtPos(EAIActionRepeat,C3DVector,long,float);
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUPBASE_MOVETOPOSPROXIMITY
    // Opt-in (chunk Q11, row 0x00940960 CAIStateGroup_VillageTaskHorn::Update; chunk 2023, row 0x0094C050 CAIStateGroup_SellToBuyer::Update,
    // where the by-value C3DVector and float are built in a 0x10-byte argument block, 0x0094C342): Ego_r.pdb / FableWin.pdb
    // ?AIAction_MoveToPosProximity@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@VC3DVector@@MAA_NW4EMovementType@@_N44PBVCThing@@4M@Z
    // (protected; retail 0x0097E890), declaration only. Needs the forward enums (FABLE_RETAIL_CAISTATEGROUPBASE_MEALACTIONS or _AIACTIONS).
    EAIActionReturn AIAction_MoveToPosProximity(EAIActionRepeat repeat, class C3DVector position, float proximity, bool& reached,
        EMovementType movement, bool, bool, bool, const CThing* thing, bool, float);   // 0x0097E890
#endif
    EAIActionReturn AIAction_DoNothing();                                // 0x0097E200
#ifdef FABLE_RETAIL_CAISTATEGROUPBASE_MINIONIDLE
    // NF51 opt-in (2026-11-17, rows 0x0090BED0 / 0x0090F320 / 0x0092C070): Ego_r.pdb 0x0084AC50 / FableWin.pdb 0x02892B60
    // ?AIAction_MinionIdle@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@XZ (protected; donor order AIAction_MinionWander 0x0084AAA0 then
    // AIAction_MinionIdle 0x0084AC50 = retail 0x0097F870 / 0x0097FA00, the catalog label), out of line. Declaration only.
    EAIActionReturn AIAction_MinionIdle();                               // 0x0097FA00
#endif
#if defined(FABLE_RETAIL_CAISTATEGROUPBASE_FILTER) || defined(FABLE_RETAIL_CAISTATEGROUPBASE_FINDAGUARD)
public:
    // Opt-in (chunk 2029, row 0x00915B60 CAIStateGroup_MoveGoodsBase::PlaceGoods; wf11, row 0x009810B0): the nested filter class of Ego_r.pdb /
    // FableWin.pdb ??0CAIFilterBase@CAIStateGroupBase@@QAE@XZ, ??1CAIFilterBase@CAIStateGroupBase@@QAE@XZ (non-virtual) and
    // ??RCAIFilterBase@CAIStateGroupBase@@UBE_NXZ (virtual, vtable slot 0: retail `mov edx,[ebx] ; call [edx]`, 0x00915CB5), and
    // ?AIAction_MoveToPreCalcRoute@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@ABVCThing@@AA_NW4EMovementType@@ABVCAIFilterBase@1@_N@Z
    // (protected, out of line at 0x0097F690; 0x00915E32 pushes the five arguments). Declarations only. Needs
    // FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS (the forward enums).
#ifdef FABLE_RETAIL_YELL_FILTER_PASS32
    class CAIFilterBase : public std::unary_function<void,bool> {
#else
    class CAIFilterBase {
#endif
    public:
        CAIFilterBase() { }                      // inline: declared only, row 0x009810B0 (which builds a derived filter) is 541 v 521
        ~CAIFilterBase() { }
        virtual bool operator()() const;
    };
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUPBASE_CAIFILTERBASE_RESTORE_PROTECTED
    // NF49 opt-in (2026-11-17, row 0x009378F0): the `public:` above (for the nested filter) leaves the members that follow public, so
    // a row defining _FINDAGUARD binds ?AIAction_PerformActionAndWait / _LookAtThing / _MoveToThingProximity@CAIStateGroupBase@@QAE..;
    // Ego_r.pdb + FableWin.pdb spell all three protected (IAE). Access label only.
protected:
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUPBASE_FILTER
protected:
    EAIActionReturn AIAction_MoveToPreCalcRoute(const CThing& thing, bool& reached, EMovementType movement, const CAIFilterBase& filter,
        bool b);                                                         // 0x0097F690
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUPBASE_PRECALCROUTEPROXIMITY
    // NF51 opt-in (2026-11-17, row 0x0097F780): Ego_r.pdb ?SetUpPreCalcNav@CAIStateGroupBase@@IAE?AVC3DVector@@ABVCThing@@@Z (0x0097F5B0)
    // and ?AIAction_MoveToPreCalcRouteProximity@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@MABVCThing@@AA_NW4EMovementType@@ABVCAIFilterBase@1@_N@Z
    // (0x0097F780), both protected and out of line. Declarations only; needs FABLE_RETAIL_CAISTATEGROUPBASE_FILTER (the nested filter).
protected:
    class C3DVector SetUpPreCalcNav(const CThing& thing);               // 0x0097F5B0
    EAIActionReturn AIAction_MoveToPreCalcRouteProximity(float proximity, const CThing& thing, bool& reached, EMovementType movement,
        const CAIFilterBase& filter, bool b);                            // 0x0097F780
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUPBASE_MOVETOPOSSIBLYBLOCKED
    // NF51 opt-in (2026-11-17, row 0x00980770): Ego_r.pdb
    // ?AIAction_MoveToPossiblyBlockedObjectAndFace@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@V?$CIntelligentPointer@VCThing@@@@AAJMMABVCAIFilterBase@1@PBVCThing@@3M@Z
    // (protected, out of line, `ret 24h`). Declaration only; needs FABLE_RETAIL_CAISTATEGROUPBASE_FILTER (the nested filter) and
    // FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS (the CIntelligentPointer forward template).
protected:
    EAIActionReturn AIAction_MoveToPossiblyBlockedObjectAndFace(CIntelligentPointer<CThing> thing, long& index, float proximity,
        float seconds, const CAIFilterBase& filter, const CThing* route, const CThing* avoid, float speed);   // 0x00980770
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUPBASE_MINIONWANDER
    // Opt-in (chunk 1024, row 0x00967D40 CAIStateGroup_TavernServer::Update): Ego_r.pdb / FableWin.pdb
    // ?AIAction_MinionWander@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EMovementType@@PAVCThingBuilding@@@Z (protected), out of line
    // in retail at 0x0097F870 (the inline WanderWithinTavern pushes the pub, then 3 = AI_MOVEMENT_WALKING). Declaration only.
    EAIActionReturn AIAction_MinionWander(EMovementType movement, class CThingBuilding* building);   // 0x0097F870
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUPBASE_GETTHINGMANAGER_PASS24
    CThingManager& GetThingManager() const;                              // 0x008FCF60
#endif
#ifdef FABLE_RETAIL_MINION_CRIMINAL_UPDATE_PASS24
protected:
    EAIActionReturn AIAction_PerformActionTargetFace(const class CCreatureActionBase& action, CIntelligentPointer<const CThing> target);
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTIONONCE
    // Nested opt-in (chunk Q22, row 0x0096CD70 CAIStateGroup_EatAtTable::Update): Ego_r.pdb
    // ?AIAction_PerformAction@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@ABVCCreatureActionBase@@@Z (protected; Ego_r 0x00848680,
    // retail 0x0097D8B0, the catalog label), out of line; the row passes a temporary action and tests the result against 2.
    // Declaration only.
    EAIActionReturn AIAction_PerformAction(const class CCreatureActionBase& action);   // 0x0097D8B0
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
    // Nested opt-in (chunk 758, row 0x0096AE50 CAIStateGroup_WhisperRetreat::UseWill): Ego_r.pdb / FableWin.pdb
    // ?AIAction_PerformActionAndWait@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@ABVCCreatureActionBase@@_N@Z (protected; retail 0x0097DB70).
#ifdef FABLE_RETAIL_CAISTATEGROUPBASE_TARGETFACE
    EAIActionReturn AIAction_PerformActionTargetFaceAndWait(const class CCreatureActionBase&,CIntelligentPointer<const CThing>,bool);
#endif
    EAIActionReturn AIAction_PerformActionAndWait(const class CCreatureActionBase& action, bool wait);   // 0x0097DB70
#endif
#if defined(FABLE_RETAIL_CAISTATEGROUPBASE_PROJECTILESTRAFE) && defined(FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS)
    // Nested opt-in (chunk Q17, row 0x009711D0 CAIStateGroup_CreatureUseCoverBase::MoveIntoCover): Ego_r.pdb
    // ?AIAction_ProjectileAttackAndStrafeToPos@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@VC3DVector@@V?$CIntelligentPointer@$$CBVCThing@@@@AA_NW4EMovementType@@_N@Z
    // (protected; retail 0x0097F3A0), declaration only.
    EAIActionReturn AIAction_ProjectileAttackAndStrafeToPos(EAIActionRepeat repeat, C3DVector pos, CIntelligentPointer<const CThing> target,
        bool& nav_route_calculated, EMovementType movement, bool param);   // 0x0097F3A0
#endif
#if defined(FABLE_RETAIL_CAISTATEGROUPBASE_PROJECTILESTRAFETHING) && defined(FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS)
    // Nested opt-in (wf5, row 0x0095E0B0 CAIStateGroup_CreatureRangedCombatFireAtSpecificTargets::Update): Ego_r.pdb / FableWin.pdb
    // ?AIAction_ProjectileAttackAndStrafeToThingProximity@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@V?$CIntelligentPointer@$$CBVCThing@@@@1MAA_NW4EMovementType@@_N@Z
    // (protected; retail 0x0097EF60, landed), declaration only.
    EAIActionReturn AIAction_ProjectileAttackAndStrafeToThingProximity(EAIActionRepeat repeat, CIntelligentPointer<const CThing> thing,
        CIntelligentPointer<const CThing> target, float proximity, bool& reached, EMovementType movement, bool param);   // 0x0097EF60
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION_NOWAIT
    // Nested opt-in (chunk 2017, row 0x00974110 CAIStateGroup_JackOfBladesBase::Summon): Ego_r.pdb
    // ?AIAction_PerformAction@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@ABVCCreatureActionBase@@@Z (protected; donor 0x00848680 just
    // before AIAction_PerformActionAndWait as retail 0x0097D8B0 / 0x0097DB70; the landed GoToBed::Update binds a pointer spelling).
    EAIActionReturn AIAction_PerformAction(const class CCreatureActionBase& action);   // 0x0097D8B0
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUPBASE_PUMPCOMBATACTIONS
    // Nested opt-in (chunk 2034, row 0x0097BDA0 CAIStateGroup_ScorpionKing::UpdateCombat): Ego_r.pdb
    // ?AIAction_PumpCombatActions@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@XZ (protected; donor 0x00848740 between AIAction_PerformAction
    // 0x00848680 and AIAction_CombatPerformActionAndWait 0x00848800 = retail 0x0097D8B0 / 0x0097D980 / 0x0097DA40). Declaration only.
    EAIActionReturn AIAction_PumpCombatActions();                        // 0x0097D980
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUPBASE_COMBATPERFORMACTION
    // Nested opt-in (chunk 854, row 0x00924C70 CAIStateGroup_KrakenAttack::Update): Ego_r.pdb / FableWin.pdb
    // ?AIAction_CombatPerformActionAndWait@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@ABVCCombatActionBase@@_N@Z (protected; retail 0x0097DA40).
    EAIActionReturn AIAction_CombatPerformActionAndWait(const class CCombatActionBase& action, bool wait);   // 0x0097DA40
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
    // Nested opt-in (chunk 755, row 0x0090C540): FableWin.pdb ?GetCreature@CAIStateGroupBase@@IBEAAVCThingAICreature@@XZ, inline
    // in retail; its body (PBrain->GetCreature()) is in engine/CAIBrain.h under FABLE_RETAIL_CAIBRAIN_GETCREATURE.
    CThingAICreature& GetCreature() const;
#endif
// Retail opt-in (Codex pass 17): original protected const accessor, FableWin donor 0288D9F0;
    // native IsRunnable 0092D6F0 calls its 008FCFC0 body before the static frame getter.
#if defined(FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD) && !(defined(FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS) && defined(FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH))
    CWorld& GetWorld() const;
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUPBASE_INTERACTWITH
    // Retail opt-in (Codex pass22,row0090E5D0): both exact original PUBLICs and method types.
    // Also used by wfD4 (row 0x0090D030 CAIStateGroup_MinionGossip::Update, landing gn): Ego_r.pdb 0x0084C7D0
    // ?AIAction_InteractWith@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@V?$CIntelligentPointer@VCThingAICreature@@@@VCCharString@@H_N@Z
    // (protected; retail 0x00981410, called at 0x0090D6F2). Declaration only.
    EAIActionReturn AIAction_InteractWith(EAIActionRepeat,CIntelligentPointer<CThingAICreature>,CCharString,int,bool);
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
    // Nested opt-in (chunk 755, row 0x0090C540): Ego_r.pdb protected AI action members (retail 0x0097E380 / 0x0097D6F0; Ego_r
    // 0x008491B0 / 0x008484A0 manglings), declarations only. The three enums are MS forward enums (the row defines the
    // enumerators it uses).
    EAIActionReturn AIAction_MoveToThingProximity(EAIActionRepeat repeat, CIntelligentPointer<const CThing> thing, float proximity,
        bool& reached, EMovementType movement, bool, bool, bool, bool, float);   // 0x0097E380
    EAIActionReturn AIAction_LookAtThing(EAIActionRepeat repeat, CIntelligentPointer<const CThing> thing, long frames, float speed);   // 0x0097D6F0
#endif
#if defined(FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS) && defined(FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH)
    // Nested opt-in (chunk 795, row 0x0092FAB0 CAIStateGroup_MinionReactToPlayerInteraction::TestOrDoInteraction): Ego_r.pdb protected
    // members, out of line in retail, declarations only: ?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ (0x008FCFC0),
    // ?GetPlayerManager@CAIStateGroupBase@@IBEAAVCPlayerManager@@XZ (0x008FCF90), ?PeekWorldMap@CAIStateGroupBase@@IBEABVCWorldMap@@XZ
    // (0x008FCFF0), ?AIAction_SpeakToTarget@..K_NJ3@Z (0x00980BD0) and the two ?AIAction_SpeakAISpeechToTarget@ overloads
    // (ABVCCharString@@_NJ 0x00981EA0, K_NJ 0x009812C0; both landed).
    CWorld& GetWorld() const;                                            // 0x008FCFC0
    CPlayerManager& GetPlayerManager() const;                            // 0x008FCF90
    const CWorldMap& PeekWorldMap() const;                               // 0x008FCFF0
    EAIActionReturn AIAction_SpeakToTarget(EAIActionRepeat repeat, CIntelligentPointer<CThingCreatureBase> speaker,
        CIntelligentPointer<const CThing> target, unsigned long speech, bool interrupt, long priority, bool wait);   // 0x00980BD0
    EAIActionReturn AIAction_SpeakAISpeechToTarget(EAIActionRepeat repeat, CIntelligentPointer<CThingCreatureBase> speaker,
        CIntelligentPointer<const CThing> target, const CCharString& speech, bool interrupt, long priority);       // 0x00981EA0
    EAIActionReturn AIAction_SpeakAISpeechToTarget(EAIActionRepeat repeat, CIntelligentPointer<CThingCreatureBase> speaker,
        CIntelligentPointer<const CThing> target, unsigned long speech, bool interrupt, long priority);            // 0x009812C0
#ifdef FABLE_RETAIL_CAISTATEGROUPBASE_SPEAKAISPEECH_WAIT
    // NF84 nested opt-in (round 7, row 0x00981EA0 and its callers): the seven-argument AIAction_SpeakAISpeechToTarget the six-argument
    // forwarder 0x00981EA0 calls with a trailing `true` (retail 0x00981350, landed: the speech name looked up in the text bank, then
    // AIAction_SpeakToTarget 0x00980BD0). Neither PDB has a seven-argument overload (TLC added the trailing flag); spelt as its sibling
    // AIAction_SpeakToTarget(..., bool interrupt, long priority, bool wait) 0x00980BD0 (Ego_r ..K_NJ3@Z) with the speech as the PDB
    // six-argument overload's `const CCharString&`. Descriptive (NOTES). Declaration only: no layout change.
    EAIActionReturn AIAction_SpeakAISpeechToTarget(EAIActionRepeat repeat, CIntelligentPointer<CThingCreatureBase> speaker,
        CIntelligentPointer<const CThing> target, const CCharString& speech, bool interrupt, long priority, bool wait);   // 0x00981350
#endif
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUPBASE_FINDAGUARD_YELL
protected:
    // Nested opt-in (wf17, row 0x00958840 CAIStateGroup_MinionReactToCrime::Update): Ego_r.pdb
    // ?AIAction_FindAGuardAndYellForHelp@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@VC3DVector@@K_N@Z (protected), out of line at 0x0097FEA0.
    // (Chunk 2015, row 0x0097FEA0 itself uses the same opt-in: Ego_r donor 0x0084B160 between AIAction_RunAwayFrom 0x0084AE40 and
    // AIAction_FleeToThingProximity 0x0084B800 = retail 0x0097FBE0 / 0x0097FEA0 / 0x009804A0, `ret 14h`.)
    EAIActionReturn AIAction_FindAGuardAndYellForHelp(C3DVector pos, unsigned long deedHandle, bool yell);   // 0x0097FEA0
public:
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUPBASE_FINDAGUARD
    // Opt-in (wf11, row 0x009810B0): the protected members (the nested CAIFilterBase is the one model above)
    // ?AIAction_FleeToThingProximity@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@V?$CIntelligentPointer@$$CBVCThingCreatureBase@@@@MABVCCreatureActionBase@@ABVCAIFilterBase@1@@Z (0x009804A0)
    // and ?AIAction_FindAGuardAndGiveMessage@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@V?$CDefPointer@$$CBVCMessageEventDef@@@@VC3DVector@@J@Z (0x009810B0).
protected:
    EAIActionReturn AIAction_FleeToThingProximity(CIntelligentPointer<const class CThingCreatureBase> thing, float proximity,
        const class CCreatureActionBase& action, const CAIFilterBase& filter);   // 0x009804A0
    EAIActionReturn AIAction_FindAGuardAndGiveMessage(CDefPointer<const class CMessageEventDef> message, C3DVector position,
        long parameter);   // 0x009810B0
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
    // Chunk 756 (row 0x009104D0): Ego_r.pdb ?PeekWorld@CAIStateGroupBase@@IBEABVCWorld@@XZ (0x008FCFA0) and
    // ?PeekThingSearchTools@CAIStateGroupBase@@IBEABVCThingSearchTools@@XZ (0x008FD000), protected, out of line in retail.
#ifdef FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
    // NF127 nested opt-in (2026-11-20, q5140, row 0x0097FEA0): this block keeps the access of the label before it, which is public
    // after the FINDAGUARD_YELL block, so such rows bound QBE spellings; Ego_r + FableWin spell both protected (IBE). Access labels
    // only (the label after the block restores public, the access the block had in those rows).
protected:
#endif
    const CWorld& PeekWorld() const;                                     // 0x008FCFA0
    const CThingSearchTools& PeekThingSearchTools() const;               // 0x008FD000
#ifdef FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
public:
#endif
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUPBASE_PEEKDEFINITIONMANAGER
    // Chunk 767 (row 0x008FCFB0): Ego_r.pdb ?PeekDefinitionManager@CAIStateGroupBase@@IBEABVCGameDefinitionManager@@XZ (donor 0x00847E00,
    // just before GetPWorldSeed 0x00847E20 as retail 0x008FCFB0 / 0x008FCFD0), protected, out of line in retail.
#ifdef FABLE_RETAIL_CAISTATEGROUPBASE_PEEKDEFINITIONMANAGER_PROTECTED
    // NF34 opt-in (2026-11-16): the block above leaves the access of whatever label precedes it (public on the default path), so
    // rows bind ?PeekDefinitionManager@CAIStateGroupBase@@QBE..; Ego_r + FableWin spell it protected (IBE). Access label only.
protected:
#endif
    const CGameDefinitionManager& PeekDefinitionManager() const;         // 0x008FCFB0
#endif
public:
#ifdef FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS
    bool IsTerminated() const { return Terminated; }
#endif
    void Terminate();                                                    // 0x008FCF40 ?Terminate@CAIStateGroupBase@@QAEXXZ
#endif // FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
    CAIBrain*         PBrain;                                            // +0x04
    EScriptAIPriority ScriptAIPriority;                                  // +0x08
    CCharString       Name;                                              // +0x0c
    bool              Terminated;                                        // +0x10
    unsigned char     Priority;                                          // +0x11
    bool              Enabled;                                           // +0x12
};

class CAIStateGroupBase {
#ifdef FABLE_RETAIL_CAISTATEGROUPBASE_FLAT_AIACTION_LOOKATPOS
protected:
    EAIActionReturn AIAction_LookAtPos(EAIActionRepeat repeat, C3DVector pos, long flags, float speed);   // 0x0097D580
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUPBASE_FLAT_AIACTION_MOVETOPOS
protected:
    EAIActionReturn AIAction_MoveToPos(EAIActionRepeat repeat, C3DVector pos, bool& reached, EMovementType movement, bool a, bool b,
                                       const CThing* avoid, bool c, float speed);                         // 0x0097EC00
#endif
public:
    void*            __vftable;                              // +0x00 vptr, or first dword of a flattened base subobject
    CAIBrain*        PBrain;                                 // +0x04
    unsigned char    ScriptAIPriority[0x4];                  // +0x08 EScriptAIPriority
    CCharStringData* Name_PStringData;                       // +0x0c CCharString::PStringData
    bool             Terminated;                             // +0x10
    unsigned char    Priority;                               // +0x11
    bool             Enabled;                                // +0x12
    unsigned char    _pad_0x13[0x1];                         // +0x13
};
