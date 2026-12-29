#ifndef FABLE_ENGINE_CAISTATEGROUP_GOTOPUB_H
#define FABLE_ENGINE_CAISTATEGROUP_GOTOPUB_H
// New header (chunk 2020, row 0x00949AB0 CAIStateGroup_GoToPub::IsRunnable). Retail class: RTTI .?AVCAIStateGroup_GoToPub@@ :
// CAIStateGroupBase : CBaseClass, vtable 0x0128BEC4 (the landed implicit destructor 0x008FDCCA destroys the five pointer members
// +0x34 .. +0x14 and tail-jumps to ~CAIStateGroupBase). Layout: Ego_r.pdb (struct_layouts_egor.tsv, sizeof 0xA8; no containers, so
// the retail offsets are the PDB's) -- the same members the landed CAIStateGroup_GameMaster::GetSeat 0x0094CB40 and FallAsleep
// 0x0094A0E0 read (PPub +0x14, PTable +0x24, PTankard +0x34, SeatIndex +0x3C, Pos +0x40, RHSet +0x4C, ActionPointIndex +0x64) and
// IsRunnable reads (NextFramePub +0x68, UnderScriptControl +0xA1). CAIStateGroup_GameMaster derives from it, so the members are
// protected. Methods: the Ego_r.pdb / FableWin.pdb spellings (protected `IAE` helpers, protected virtual `MAE` overrides) at their
// retail addresses (Ego_r donor order GetObjectWithScriptName .. IsStaffed .. GetSeat .. FreeSeat .. GetBar = retail 0x00947EB0,
// 0x00947FB0, 0x009482A0, 0x009486D0, 0x009490D0; each body checked: GetSeat `ret 8`, FreeSeat frees PTable's seat through
// CTCTavernTable at ActionPointIndex). GetSeat's two parameters default to NULL: IsRunnable 0x00949D7C..0x0094A0B7 expands exactly
// GetSeat's no-table branch (0x009483A9..0x009486CD) with the table / seat tests folded away, while the scripted call
// 0x00949C89 passes both. Parameter names are descriptive.
#ifdef FABLE_RETAIL_CAISTATEGROUP_GOTOPUB
#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
class CThing; class CThingObject; class CThingBuilding; class CThingAICreature;
class CAIStateGroup_GoToPub : public CAIStateGroupBase {
public:
#ifndef FABLE_RETAIL_CAISTATEGROUP_GOTOPUB_IMPLICIT_CTOR   // opt-in (account C, 2026-12-26; row 0x00900173), rule R1: both PDBs mark this constructor compiler-generated and the class has an Alloc factory; the macro drops the declaration
    CAIStateGroup_GoToPub();                                                // ??0CAIStateGroup_GoToPub@@QAE@XZ
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUP_GOTOPUB_OVERRIDES   // opt-in (account C, 2026-12-26): the own virtual functions of the class table that the branch leaves out, names and letters of the PDBs
protected:
    virtual bool InitCreaturePosition();                                         // slot 3  0x00948060
    virtual void OnReplace();                                                    // slot 10 0x009498B0
    virtual void InitStateGroup(const CWorld& world, CThingAICreature& creature); // slot 13 0x00947DB0
public:
#endif
protected:
    virtual bool IsRunnable();                                              // 0x00949AB0 ?IsRunnable@CAIStateGroup_GoToPub@@MAE_NXZ
    virtual void Update();                                                  // ?Update@CAIStateGroup_GoToPub@@MAEXXZ
    CThingObject* GetObjectWithScriptName(const CCharString& script_name);  // 0x00947EB0
    bool IsStaffed();                                                       // 0x00947FB0
    bool GetSeat(CThing* table = 0, const CCharString* seat_name = 0);      // 0x009482A0
    void FreeSeat();                                                        // 0x009486D0
    bool GetBar();                                                          // 0x009490D0
#ifdef FABLE_RETAIL_CAISTATEGROUP_GOTOPUB_BARPOINT_DECLS
    // Ego_r.pdb / FableWin.pdb ?WalkToPoint@CAIStateGroup_GoToPub@@IAE_NABVC3DVector@@ABVCRightHandedSet@@@Z and
    // ?FreeBarPoint@CAIStateGroup_GoToPub@@IAEXXZ, ?GetPayPoint@CAIStateGroup_GoToPub@@IAE_NXZ, ?PayMoney@CAIStateGroup_GoToPub@@IAE_NXZ
    // (protected). Declarations only.
    bool WalkToPoint(const C3DVector& pos, const CRightHandedSet& rh_set);  // 0x0094A6D0
    void FreeBarPoint();                                                    // 0x00949320
    bool GetPayPoint();                                                     // 0x009492A0
    bool PayMoney();                                                        // 0x0094A840
#endif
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
#ifdef FABLE_RETAIL_CAISTATEGROUP_GOTOPUB_PLAYANIMS
    // Opt-in (C_NHEAD_5): Ego_r.pdb, FableWin.pdb and Ego_d.pdb have these six as protected members (IAE). Declarations only.
    bool FallAsleep();                                                      // 0x0094A0E0
    bool Listen();                                                          // 0x0094A190
    bool SlumpDrunk();                                                      // 0x0094A200
    bool TellStory();                                                       // 0x0094A2B0
    bool PlayAnims(const CCharString& into_anim, const CCharString& loop_anim, const CCharString& out_anim, long loop_count);   // 0x00948D40
    bool PlayAnims(const CCharString& into_anim, const CCharString& loop_anim, const CCharString& out_anim, float seconds);     // 0x00948EF0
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
FABLE_STATIC_ASSERT_AT(60, sizeof(CAIStateGroup_GoToPub) == 0xa8);
#endif // FABLE_RETAIL_CAISTATEGROUP_GOTOPUB
#if defined(FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC) && !defined(FABLE_RETAIL_CAISTATEGROUP_GOTOPUB)
// Without the retail model: the class's static registry entry points only (no layout).
#include "rebuild_abi.h"
class CCharString; class CAIStateGroupBase;
class CAIStateGroup_GoToPub { public: static CCharString FABLE_FASTCALL GetName(); static CAIStateGroupBase* FABLE_FASTCALL Alloc(); };
#endif
#endif // FABLE_ENGINE_CAISTATEGROUP_GOTOPUB_H
