// CTCMultiStrike: class body of headers/CTCMultiStrike.h (complete header there)
class CTCMultiStrike : public CTCBase {
public:
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_MULTI_STRIKE; }
    virtual ETCInterfaceType GetInterfaceType() const;
    static CTCBase* __fastcall Alloc(CThing&);
    static CCharString __fastcall StatGetClassTypeName();
    virtual CCharString GetClassTypeName() const;
    CTCMultiStrike(CThing&);
    virtual ~CTCMultiStrike();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnKill();
    virtual void OnRemove();
    float GetPerHitDamageMultiplier() const;
    void StartMultiHit(const CHitParameters&,CThing*);
    void SetAICasting(long);
    bool IsStrikeStarted() const;
    void ApplyEffectOnWeapon(CThing*);
    void RemoveEffectOnWeapon(CThing*);
    bool IsLastHit() const;
    void CancelForCutscene();
    void CancelMove();
private:
    void FinalCleanup();
    CDefPointer<const CSpecialAbilitiesMultiStrikeDef> PDef;                 // +0x0C
    long SpellLevel;                                                         // +0x10
    bool StrikeStarted;                                                      // +0x14
    long DelayTimer;                                                         // +0x18
    long NumHits;                                                            // +0x1C
#if defined(FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT) || defined(FABLE_RETAIL_PASS22_MULTI_STRIKE_WEAPON)
    NHitLocations::CHitLocation* PHitLocation;
#else
    CHitLocation* PHitLocation;
#endif                                              // +0x20
    CIntelligentPointer<CThing> PWeapon;                                     // +0x24
    C3DVector PointOfHit;                                                    // +0x2C
    C3DVector HitDirection;                                                  // +0x38
    CIntelligentPointer<CThing> PTarget;                                     // +0x44
    std::vector<CIntelligentPointer<CThing>,std::allocator<CIntelligentPointer<CThing> > > ParticleEffects;   // +0x4C

};

class CTCMultiStrike : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCMultiStrike();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnKill();
    virtual void OnRemove();

#ifdef FABLE_RETAIL_CTCMULTISTRIKE_CANCELMOVE
    // Opt-in (PLAN7 Q2, row 0x007CC9B0): Ego_r.pdb / FableWin.pdb ?CancelMove@CTCMultiStrike@@QAEXXZ (public, non-virtual; retail
    // 0x007CC9B0 `mov ecx,[ecx+4] ; push 87h ; call CThing::RemoveTC`). Declaration only: no layout change.
public:
    void CancelMove();                                       // 0x007CC9B0
#endif
#ifdef FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT
public:
bool IsStrikeStarted()const{return StrikeStarted;}
void StartMultiHit(const CHitParameters&,CThing*);
#endif
public:
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_MULTI_STRIKE; }
    void ApplyEffectOnWeapon(CThing* weapon);                // 0x007CCF50
    void RemoveEffectOnWeapon(CThing* weapon);               // 0x007CC9E0
#ifdef FABLE_RETAIL_CTCMULTISTRIKE_MEMBERS
    CTCMultiStrike(CThing& thing);                           // 0x007CD390
    CDefPointer<const CSpecialAbilitiesMultiStrikeDef> PDef;                 // +0x0C
    long SpellLevel;                                                         // +0x10
    bool StrikeStarted;                                                      // +0x14
    long DelayTimer;                                                         // +0x18
    long NumHits;                                                            // +0x1C
#if defined(FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT) || defined(FABLE_RETAIL_PASS22_MULTI_STRIKE_WEAPON)
    NHitLocations::CHitLocation* PHitLocation;
#else
    CHitLocation* PHitLocation;
#endif                                              // +0x20
    CIntelligentPointer<CThing> PWeapon;                                     // +0x24
    C3DVector PointOfHit;                                                    // +0x2C
    C3DVector HitDirection;                                                  // +0x38
    CIntelligentPointer<CThing> PTarget;                                     // +0x44
    std::vector<CIntelligentPointer<CThing>,std::allocator<CIntelligentPointer<CThing> > > ParticleEffects;   // +0x4C
#endif
#ifdef FABLE_RETAIL_CTCMULTISTRIKE_VSLOTS2
// agentFAM04 (2026-11-11): retail virtuals and the non-virtual they call (Ego_r.pdb / FableWin.pdb spellings; TLC vtable slots aligned with the Xbox 360 Test PDB order). Declarations only (no layout change).
public:
private:
    void FinalCleanup();                                                 // 0x007CCD70 ?FinalCleanup@CTCMultiStrike@@AAEXXZ
public:
#endif // FABLE_RETAIL_CTCMULTISTRIKE_VSLOTS2
};
