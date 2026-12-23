// CTCBerserk: class body of headers/CTCBerserk.h (complete header there)
class CTCBerserk:public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCBerserk();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnKill();
    virtual void OnRemove();

#ifdef FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT
public:
static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType(){return TCI_BERSERK;}
void IncreaseBerserkDamageToMeMultiplier();
#endif
#ifdef FABLE_RETAIL_CTCBERSERK_WEAPONTRAIL
 // Row 0x00839100: Ego_r.pdb ?GetWeaponTrailAttack@CTCBerserk@@QBEJXZ / ?GetWeaponTrailKnockDown@CTCBerserk@@QBEJXZ
 // (retail 0x0078BED0 / 0x0078BEE0, landed under a descriptive name). Declarations only (and StatGetInterfaceType when ONHIT is off).
public:
#ifndef FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT
static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType(){return TCI_BERSERK;}
#endif
long GetWeaponTrailAttack() const;                                       // 0x0078BED0
long GetWeaponTrailKnockDown() const;                                    // 0x0078BEE0
#endif
#ifdef FABLE_RETAIL_CTCBERSERK_CANBERSERKBLOCK
 // LF1 opt-in (link-first, row 0x0078BEF0): Ego_r.pdb 0x00792F50 / FableWin.pdb 0x0267ACC0 ?CanBerserkBlock@CTCBerserk@@QBE_NXZ, right after
 // the two weapon-trail getters (`mov eax,[ecx+68h] ; mov al,[eax+180h] ; ret`: PDef->CanBlockWhileBerserked). Declaration only.
public:
bool CanBerserkBlock() const;                                            // 0x0078BEF0
#endif
#ifdef FABLE_RETAIL_CTCBERSERK_INITABILITY_PASS29
public: void InitAbility();
#endif
public:void PlayHitEffectAtPos(const C3DVector& pos)const;
#ifdef FABLE_RETAIL_CTCBERSERK_CTOR
 // Nested opt-in (agent1022, row 0x0078C210): Ego_r.pdb / FableWin.pdb ??0CTCBerserk@@QAE@AAVCThing@@@Z (retail 0x0078C210, `ret 4`,
 // vtable 0x0126BB94) and the private ?SetLevel@CTCBerserk@@AAEXXZ (retail 0x0078BF00, landed). Declarations only, no layout change.
 CTCBerserk(CThing& thing);                                              // 0x0078C210
private:
 void SetLevel();                                                        // 0x0078BF00
public:
#endif
private:
 long Timer,DarkenEnvTimer;float StrengthPercentage,MaxIncreaseInStrength,ReleasedAnimationTimer;
 long AnimTimer;float BerserkDamageToMe,BerserkDamageToEnemy,BerserkScale,RumbleLevel,RumbleSmoothness,RumbleAttack,RumbleDecay;
 unsigned long BerserkingLoopingSound;long SpellLevel;bool JustReleased,AbilityInitialised;
 std::vector<CIntelligentPointer<CThing> > DependentThings;CIntelligentPointer<CThing> StartUpEffect,BerserkBodyEffect;
 CDefPointer<const CSpecialAbilitiesBerserkDef> PDef;void* RadialBlurFadeKey;bool Paused,Pausable,IsInCutscene;
#ifdef FABLE_RETAIL_CTCBERSERK_FRAMEUPDATE
    // Nested opt-in (hand3c3, row 0x0078D250 CTCBerserk::FrameUpdate): Ego_r.pdb / FableWin.pdb / Ego_d.pdb ?FrameUpdate@CTCBerserk@@UAEXXZ
    // (CTCBase slot 9, retail 0x0078D250) and the public ?CleanupAbility@CTCBerserk@@QAEX_N@Z (out of line at 0x0078CD80: FrameUpdate
    // pushes 0 and calls it at 0x0078D7CE, CancelForCutscene 0x0078D210 pushes 1). Declarations only, no layout change.
public:
    void CleanupAbility(bool in_cutscene);                              // 0x0078CD80
#endif
#ifdef FABLE_RETAIL_CTCBERSERK_CANCELFORCUTSCENE
    // Nested opt-in (b12 landing, row 0x0078D210): Ego_r.pdb / FableWin.pdb ?CancelForCutscene@CTCBerserk@@QAEXXZ (public, retail 0x0078D210).
    // Needs FABLE_RETAIL_CTCBERSERK_FRAMEUPDATE for CleanupAbility. Declaration only, no layout change.
public:
    void CancelForCutscene();                                           // 0x0078D210
#endif
};

class CTCBerserk {
public:
#ifndef FABLE_RETAIL_CTCBERSERK_VSLOTS
    void*            __vftable;                              // +0x00 vptr, or first dword of a flattened base subobject
#endif
    unsigned char    _pad_0x04[0x4];                         // +0x04
    unsigned char    _pad_0x08[0x4];                         // +0x08
    long             Timer;                                  // +0x0c
    long             DarkenEnvTimer;                         // +0x10
    float            StrengthPercentage;                     // +0x14
    float            MaxIncreaseInStrength;                  // +0x18
    float            ReleasedAnimationTimer;                 // +0x1c
    long             AnimTimer;                              // +0x20
    float            BerserkDamageToMe;                      // +0x24
    float            BerserkDamageToEnemy;                   // +0x28
    float            BerserkScale;                           // +0x2c
    float            RumbleLevel;                            // +0x30
    float            RumbleSmoothness;                       // +0x34
    float            RumbleAttack;                           // +0x38
    float            RumbleDecay;                            // +0x3c
    unsigned long    BerserkingLoopingSound;                 // +0x40
    long             SpellLevel;                             // +0x44
    bool             JustReleased;                           // +0x48
    bool             AbilityInitialised;                     // +0x49
    unsigned char    _pad_0x4a[0x2];                         // +0x4a
    unsigned char    DependentThings[0xc];                   // +0x4c vector<CIntelligentPointer<CThing>,std::allocator<CIntelligentPointer<CThing>_>_>
    unsigned char    StartUpEffect[0x8];                     // +0x58 CIntelligentPointer<CThing>
    unsigned char    BerserkBodyEffect[0x8];                 // +0x60 CIntelligentPointer<CThing>
    CDefPointeeBase* PDef_Object;                            // +0x68 CDefPointer<CSpecialAbilitiesBerserkDef_const_>::Object
    void*            RadialBlurFadeKey;                      // +0x6c
    bool             Paused;                                 // +0x70
    bool             Pausable;                               // +0x71
    bool             IsInCutscene;                           // +0x72
    unsigned char    _pad_0x73[0x1];                         // +0x73
#ifdef FABLE_RETAIL_CTCBERSERK_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals missing from this declaration, declaration only (no layout change).
    // Slots: the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots; spellings: Ego_r / FableWin name sets.
public:
    virtual bool HasFrameUpdate() const;  // slot 8, 0x0078DAF0
public:
#endif
};
