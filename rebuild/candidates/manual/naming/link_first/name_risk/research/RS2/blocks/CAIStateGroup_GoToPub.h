// CAIStateGroup_GoToPub: class body of headers/CAIStateGroup_GoToPub.h (complete header there)
class CAIStateGroup_GoToPub : public CAIStateGroupBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
protected:
    virtual void InitStateGroup(const CWorld &, CThingAICreature &);
    virtual bool IsRunnable();
    virtual void Update();
    virtual bool InitCreaturePosition();
    virtual void OnReplace();

public:
    CAIStateGroup_GoToPub();                                                // ??0CAIStateGroup_GoToPub@@QAE@XZ
protected:
    CThingObject* GetObjectWithScriptName(const CCharString& script_name);  // 0x00947EB0
    bool IsStaffed();                                                       // 0x00947FB0
    bool GetSeat(CThing* table = 0, const CCharString* seat_name = 0);      // 0x009482A0
    void FreeSeat();                                                        // 0x009486D0
    bool GetBar();                                                          // 0x009490D0
#ifdef FABLE_RETAIL_CAISTATEGROUP_GOTOPUB_UPDATE_PASS24
    bool ChooseAction(bool during_pub_time);
    bool Drink();
    bool PayAtBar();
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUP_GOTOPUB_PAYMENTREPLY
    // Opt-in (B3, row 0x00947E20): Ego_r.pdb / FableWin.pdb ?GetPaymentRequestReplyMessage@CAIStateGroup_GoToPub@@IAE_NXZ (protected).
    bool GetPaymentRequestReplyMessage();                                   // 0x00947E20
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUP_GOTOPUB_WALKTOSEATANDSIT
    // Opt-in (egod e12, row 0x00949580): Ego_r.pdb / FableWin.pdb ?WalktoSeatAndSit@CAIStateGroup_GoToPub@@IAE_N_N@Z (protected;
    // Ego_d parameter name). Declaration only.
    bool WalktoSeatAndSit(bool during_pub_time);                            // 0x00949580
#endif
    CIntelligentPointer<CThingBuilding>   PPub;                             // +0x14
    CIntelligentPointer<CThingObject>     PBar;                             // +0x1C
    CIntelligentPointer<CThingObject>     PTable;                           // +0x24
    CIntelligentPointer<CThingAICreature> PBarman;                          // +0x2C
    CIntelligentPointer<CThing>           PTankard;                         // +0x34
    long            SeatIndex;                                              // +0x3C
    C3DVector       Pos;                                                    // +0x40
    CRightHandedSet RHSet;                                                  // +0x4C
    long            ActionPointIndex;                                       // +0x64
    long            NextFramePub;                                           // +0x68
    long            FrameLeavePub;                                          // +0x6C
    bool            Sitting;                                                // +0x70
    long            BarActionPointIndex;                                    // +0x74
    C3DVector       BarPos;                                                 // +0x78
    CRightHandedSet BarRHSet;                                               // +0x84
    long            BarIndex;                                               // +0x9C
    bool            HandsOffMode;                                           // +0xA0
    bool            UnderScriptControl;                                     // +0xA1
    long            TimeBeforeAskingForBeer;                                // +0xA4
public:
    static void CheckRetailLayout() {
        FABLE_STATIC_ASSERT_AT(53, offsetof(CAIStateGroup_GoToPub, PPub) == 0x14);
        FABLE_STATIC_ASSERT_AT(54, offsetof(CAIStateGroup_GoToPub, SeatIndex) == 0x3c);
        FABLE_STATIC_ASSERT_AT(55, offsetof(CAIStateGroup_GoToPub, ActionPointIndex) == 0x64);
        FABLE_STATIC_ASSERT_AT(56, offsetof(CAIStateGroup_GoToPub, NextFramePub) == 0x68);
        FABLE_STATIC_ASSERT_AT(57, offsetof(CAIStateGroup_GoToPub, UnderScriptControl) == 0xa1);
    }
#ifdef FABLE_RETAIL_CAISTATEGROUP_GOTOPUB_ALLOC_DECLS
    // Opt-in (agent BEH, 2026-12-06, row 0x00902582 CAIStateGroup_GoToPub::Alloc): the static factory
    // ?Alloc@CAIStateGroup_GoToPub@@SIPAVCAIStateGroupBase@@XZ (Ego_r.pdb + FableWin.pdb). Declarations only, no layout change.
public:
    static class CAIStateGroupBase* FABLE_FASTCALL Alloc();
#endif
};

class CAIStateGroup_GoToPub {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
protected:
    virtual void InitStateGroup(const CWorld &, CThingAICreature &);
    virtual bool IsRunnable();
    virtual void Update();
    virtual bool InitCreaturePosition();
    virtual void OnReplace();
 public: static CCharString FABLE_FASTCALL GetName(); static CAIStateGroupBase* FABLE_FASTCALL Alloc(); };
