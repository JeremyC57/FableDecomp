// CModeStandBase: class body of headers/CModeStandBase.h (complete header there)
class CModeStandBase : public CTCCreatureModeManager::CModeBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void AnimUpdate(CAnimateThing &);
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual float GetMovementSpeed(const C3DVector &, const C3DVector &, EMovementType) const;
    virtual bool IsAllowingPlayerSpecialMovementMoves() const;

public:
    CModeStandBase(CThing& thing);                                       // ??0CModeStandBase@@QAE@AAVCThing@@@Z
#ifdef FABLE_RETAIL_CMODESTANDBASE_ANIMUPDATE
    // NF130 opt-in (q6453, row 0x00862EC0 CModeStandBase::AnimUpdate): Ego_r.pdb 0x00817670 / FableWin.pdb 0x0283F510
    // ?AnimUpdate@CModeStandBase@@UAEXAAVCAnimateThing@@@Z (CModeBase slot 2; also declared by the PASS22_VTABLE opt-in), and the two
    // private helpers it calls, Ego_r.pdb 0x008164C0 ?UpdateIdleAnim@CModeStandBase@@AAEXAAVCAnimateThing@@@Z (retail 0x00862780) /
    // Ego_r.pdb 0x008171F0 / FableWin.pdb 0x0283FC60 ?UpdateWalkingAnim@CModeStandBase@@AAEXAAVCAnimateThing@@@Z (retail 0x00862AA0; both
    // landed self leaves). Declarations only: no layout change.
private:
    void UpdateIdleAnim(CAnimateThing& animation);                       // 0x00862780
    void UpdateWalkingAnim(CAnimateThing& animation);                    // 0x00862AA0
public:
#endif
    virtual ~CModeStandBase();                                           // 0x0073D860 ??1CModeStandBase@@UAE@XZ
    long        IdleCounter;                                             // +0x1c
    long        FramesToKeepUpdatingMovement;                            // +0x20
    bool        ForceAddNewAnims;                                        // +0x24
    float       MaxRunSpeed;                                             // +0x28
    float       MaxJogSpeed;                                             // +0x2c
    float       MaxWalkSpeed;                                            // +0x30
    CCharString PoseAnimName;                                            // +0x34
    CCountedPointer<NAnimationEntryBodge::CAnimEntryLite> PStandAnimation;     // +0x38
    CCountedPointer<NAnimationEntryBodge::CAnimEntryLite> PSlowWalkAnimation;  // +0x40
    CCountedPointer<NAnimationEntryBodge::CAnimEntryLite> PWalkAnimation;      // +0x48
    CCountedPointer<NAnimationEntryBodge::CAnimEntryLite> PJogAnimation;       // +0x50
    CCountedPointer<NAnimationEntryBodge::CAnimEntryLite> PRunAnimation;       // +0x58
    CCountedPointer<NAnimationEntryBodge::CAnimEntryLite> PSprintAnimation;    // +0x60
};

struct CModeStandBase {
    void*            __vftable;                              // +0x00 vptr, or first dword of a flattened base subobject
    unsigned char    _pad_0x04[0x4];                         // +0x04
    unsigned char    _pad_0x08[0x4];                         // +0x08
    unsigned char    _pad_0x0c[0x4];                         // +0x0c
    unsigned char    _pad_0x10[0x4];                         // +0x10
    unsigned char    _pad_0x14[0x4];                         // +0x14
    unsigned char    _pad_0x18[0x4];                         // +0x18
    long             IdleCounter;                            // +0x1c
    long             FramesToKeepUpdatingMovement;           // +0x20
    bool             ForceAddNewAnims;                       // +0x24
    unsigned char    _pad_0x25[0x3];                         // +0x25
    float            MaxRunSpeed;                            // +0x28
    float            MaxJogSpeed;                            // +0x2c
    float            MaxWalkSpeed;                           // +0x30
    CCharStringData* PoseAnimName_PStringData;               // +0x34 CCharString::PStringData
    CAnimEntryLite*  PStandAnimation_Data;                   // +0x38 CCountedPointer<NAnimationEntryBodge::CAnimEntryLite>::Data
    CCPPointerInfo*  PStandAnimation_Info;                   // +0x3c CCountedPointer<NAnimationEntryBodge::CAnimEntryLite>::Info
    CAnimEntryLite*  PSlowWalkAnimation_Data;                // +0x40 CCountedPointer<NAnimationEntryBodge::CAnimEntryLite>::Data
    CCPPointerInfo*  PSlowWalkAnimation_Info;                // +0x44 CCountedPointer<NAnimationEntryBodge::CAnimEntryLite>::Info
    CAnimEntryLite*  PWalkAnimation_Data;                    // +0x48 CCountedPointer<NAnimationEntryBodge::CAnimEntryLite>::Data
    CCPPointerInfo*  PWalkAnimation_Info;                    // +0x4c CCountedPointer<NAnimationEntryBodge::CAnimEntryLite>::Info
    CAnimEntryLite*  PJogAnimation_Data;                     // +0x50 CCountedPointer<NAnimationEntryBodge::CAnimEntryLite>::Data
    CCPPointerInfo*  PJogAnimation_Info;                     // +0x54 CCountedPointer<NAnimationEntryBodge::CAnimEntryLite>::Info
    CAnimEntryLite*  PRunAnimation_Data;                     // +0x58 CCountedPointer<NAnimationEntryBodge::CAnimEntryLite>::Data
    CCPPointerInfo*  PRunAnimation_Info;                     // +0x5c CCountedPointer<NAnimationEntryBodge::CAnimEntryLite>::Info
    CAnimEntryLite*  PSprintAnimation_Data;                  // +0x60 CCountedPointer<NAnimationEntryBodge::CAnimEntryLite>::Data
    CCPPointerInfo*  PSprintAnimation_Info;                  // +0x64 CCountedPointer<NAnimationEntryBodge::CAnimEntryLite>::Info
};
