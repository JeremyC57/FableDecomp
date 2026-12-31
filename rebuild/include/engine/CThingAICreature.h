#ifndef FABLE_ENGINE_CTHINGAICREATURE_H
#define FABLE_ENGINE_CTHINGAICREATURE_H
#ifdef FABLE_RETAIL_CTHINGAICREATURE
// Retail opt-in (2026-11-03, row 0x005EB9E0): the retail class chain. RTTI .?AVCThingAICreature@@ : CThingCreatureBase (ghidra_out/
// rtti_bases.tsv); sizeof 0x1D8 in retail (the default branch's STLport layout below). The members after the base (Ego_r.pdb
// CThingAICreature, RelationshipsInit .. Suspenders) stay opaque here. Needs the retail CThingCreatureBase chain
// (FABLE_RETAIL_CTHINGCREATUREBASE with FABLE_RETAIL_CTHINGGAMEOBJECT, FABLE_RETAIL_CTHINGPHYSICAL and the CThing chain).
// CTCTavernGame::FrameUpdate tests its game master through CIntelligentPointer<CThingAICreature> (IS_THING_ALIVE: GetPItem 0x00A01B50,
// then CThing::Dead, bit 0 of +0x91).
#include "engine/CThingCreatureBase.h"
#ifdef FABLE_RETAIL_CTHINGAICREATURE_SUSPENDERS
#include "stlport/fable_map.h"                                     // Suspenders (opt-in below)
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#include "engine/CIntelligentPointer.h"
class CThingBuilding;
#endif
class C3DVector; class CThingAICreatureInit; class CBrainDef;
#ifdef FABLE_RETAIL_CTHINGAICREATURE_SCRIPTPRIORITY
#if defined(_MSC_VER)
enum EScriptAIPriority;                                                  // chunk 1010b: MS forward enum
#else
enum EScriptAIPriority { };
#endif
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_DEBUGRENDER
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CEnginePrimitiveHandle.h"
class CAIBrain; class CEnginePrimitivePrepareInfo;   // chunk 801
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_MESSAGERANGE
class CMessageEvent;                                                     // chunk 765
#endif
#ifdef FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
class CEngineGraphic;
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_TYPED_MEMBERS
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CEnginePrimitiveHandle.h"
class CThingBuilding; class CBrainOutput; class CAIBrain; class CVillageTask;
#endif
class CThingAICreature : public CThingCreatureBase {
#ifdef FABLE_RETAIL_FOOD_HALL_GATHER
public:
    C3DVector GetGatherPosInBuilding(CIntelligentPointer<const CThingBuilding> building) const;
private:
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_CTOR   // agent BEH8 (row 0x005272E0 CThingAICreature::Alloc): the default ctor, Ego_r.pdb + FableWin.pdb ??0CThingAICreature@@QAE@XZ; user-declared public (R1_CTOR_FLAGS.tsv); declaration only
public: CThingAICreature();                                   // 0x00831F80
private:
#endif
#ifdef FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS
public:
    EAIStateGroupType GetCurrentStateGroupType() const;
#endif

#ifdef FABLE_RETAIL_AI_CREATURE_ONHIT_PASS29
public: virtual void OnHit(CHitParameters&);
protected: virtual bool IsNewAttackerGreaterThreat(const CThingCreatureBase&,const CThingCreatureBase&)const;
#endif

#ifdef FABLE_RETAIL_AI_RELATIONSHIPS_PASS29
public: virtual void InitialActivate();
private:
#endif

#ifdef FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
protected:
 virtual const CEngineGraphic * GetCurrentGraphic() const;
public:
 virtual bool FeelsGravity() const;
 virtual float GetFOV() const;
#ifdef FABLE_RETAIL_FLIGHT_PASS29
 virtual float GetMaxFlyingSpeed(const C3DVector&) const;
#endif
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_ONCOLLISION
public:
 // BEH17 add-only opt-in (slot-41 unit, row 0x00832840): Ego_r.pdb (0x00539E10) / FableWin.pdb (0x01D74860)
 // ?OnCollision@CThingAICreature@@UAEXW4ECollideType@@ABVC3DVector@@1PAVCThing@@@Z, retail 0x00832840 = slot 41 of the CThingAICreature
 // vftable 0x0127293C (RTTI). The override of CThing slot 41: needs FABLE_RETAIL_CTHING_ORIGINAL_VTABLE. Declaration only.
 virtual void OnCollision(ECollideType p0, const C3DVector& p1, const C3DVector& p2, CThing* p3);
#endif

public:
#ifdef FABLE_RETAIL_CTHINGAICREATURE_PEEKPLOUDESTDETECTABLESOUND
    // Opt-in (CX1, row 0x0082FEC0): Ego_r.pdb 0x00536CA0 / FableWin.pdb ?PeekPLoudestDetectableSound@CThingAICreature@@QBEPBVCThingGameObject@@XZ
    // (out of line, retail 0x0082FEC0 `xor eax,eax ; ret`, between DrawIsDisplayingInformation 0x0082FE90 and GetMaxRunningSpeed 0x0082FED0).
    // Declaration only.
    const CThingGameObject* PeekPLoudestDetectableSound() const;         // 0x0082FEC0
#endif
#ifdef FABLE_RETAIL_KID_MOTHER_REFERENCE_PASS23
    // Both original public const PeekMotherCreature declarations; native+180 intelligent pointer.
    const CThingAICreature* PeekMotherCreature()const{return MotherCreature.Get();}
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_GETMOTHERCREATURE
    // NF67 opt-in (round 7, row 0x00915190 CAIStateGroup_KidHurtSelfRunToMother::Cleanup): FableWin.pdb
    // ?GetMotherCreature@CThingAICreature@@QBEPAV1@XZ (const, returns the mutable pointer), inline in retail (0x009151EA `lea ecx,[eax+180h]`,
    // GetPItem 0x00A01B50; the result then takes the non-const GetTC lookup 0x0040F020). Needs the MotherCreature member
    // (FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING + _SAVE). Body only, no layout change.
    CThingAICreature* GetMotherCreature()const{return MotherCreature.Get();}
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_ANIMEXISTS
    // Retail opt-in (agentNF9, row 0x00830F20): Ego_r.pdb / FableWin.pdb ?AnimExists@CThingAICreature@@MBE_NABVCCharString@@_N@Z (protected
    // const virtual, the override of CThingCreatureBase's slot 73: CThingAICreature vtable 0x0127293C slot 73 = 0x00830F20). Declaration only.
protected:
    virtual bool AnimExists(const CCharString& name, bool useModeFilterOnly) const;   // 0x00830F20
public:
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_DRAINED
    void SuspendAI(bool suspend,void* suspender);
    void ForceAIReset();
#endif
    // Header wave 2026-11-03 (row 0x00522A20): Ego_r.pdb ?Alloc@CThingAICreature@@SIPAVCClass@@XZ.
    static CClass* __fastcall Alloc();
#ifdef FABLE_RETAIL_CTHINGAICREATURE_ISSTATEGROUPPRESENTANDENABLED
    // LF5 opt-in (link-first, row 0x008302C0): Ego_r.pdb 0x005370E0 + FableWin.pdb 0x01D763A0
    // ?IsStateGroupPresentAndEnabled@CThingAICreature@@QBE_NABVCCharString@@@Z, out of line in retail at 0x008302C0 (`mov ecx,[ecx+1A8h] ;
    // jmp CAIBrain::IsStateGroupPresentAndEnabled 0x0088B980`, the PBrain forwarder before SetStateGroupEnabled 0x008302D0). Declaration only.
    bool IsStateGroupPresentAndEnabled(const CCharString& name) const;  // 0x008302C0
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_STATEGROUPENABLED
    // Retail opt-in (w22 agent2007, row 0x006DE8C0 CTCTrophy::OnShowTrophyPerformAction): Ego_r.pdb / FableWin.pdb
    // ?SetStateGroupEnabled@CThingAICreature@@QAEXABVCCharString@@_N@Z, out of line in retail at 0x008302D0 (`mov ecx,[ecx+1A8h] ; jmp
    // CAIBrain::SetStateGroupEnabled 0x0088B9E0`, the PBrain forwarder; Ego_r donor order IsStateGroupPresentAndEnabled 0x005370E0 /
    // SetStateGroupEnabled 0x005370F0 / SetAllStateGroupsEnabled 0x00537100). Declaration only.
    void SetStateGroupEnabled(const CCharString& name, bool enabled);   // 0x008302D0
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_ONHEROPUSH_ONE
    // Opt-in (row 0x00726340), off by default: ?OnHeroPush@CThingAICreature@@QAEXABVCThing@@MABVC3DVector@@@Z of Ego_r.pdb. Declaration only, no layout change.
    void OnHeroPush(const CThing& pusher, float distance, const C3DVector& direction);   // 0x008328D0
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_SETALLSTATEGROUPSENABLED
    // Opt-in (NF433, row 0x0088F6E0 CGameScriptInterface::EntitySetAllStategroupsEnabled): Ego_r.pdb / FableWin.pdb
    // ?SetAllStateGroupsEnabled@CThingAICreature@@QAEX_N@Z, out of line in retail at 0x008302E0 (the row's call). Declaration only.
    void SetAllStateGroupsEnabled(bool enabled);                         // 0x008302E0
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS
    // Nested opt-in (chunk 1016, row 0x00934E50 via CMessageEvent::GetPOriginator<CThingAICreature>): FableWin.pdb
    // ?StatGetTypeFlags@CThingAICreature@@SIKXZ (static fastcall, inline in retail: the type test `not eax ; test al,1Fh`, 0x00934E9D).
    static unsigned long __fastcall StatGetTypeFlags() { return 0x1f; }
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_ISRESPONDINGTOFOLLOWANDWAIT
    // Retail opt-in (chunk Q26, row 0x00846DD0 CCreatureAction_PerformExpression::FinishAction): Ego_r.pdb
    // ?IsRespondingToFollowAndWait@CThingAICreature@@QBE_NXZ (no out-of-line copy in retail: the caller tests bit 2 of +0x1C9 in place,
    // `test byte ptr [eax+1C9h],bl` with bl = 4 at 0x0084710D). A declaration with its body only: no layout change.
    bool IsRespondingToFollowAndWait() const { return RespondingToFollowAndWait; }
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_STATGETTYPE
    // Nested opt-in (chunk 853, row 0x0050A650): FableWin.pdb ?StatGetType@CThingAICreature@@SIJXZ (inline); retail
    // GetAllLeafThings<CThingAICreature> 0x00516830 scans type list 1 (`push 1 ; call PeekTypeList`). No layout change.
    static long __fastcall StatGetType() { return 1; }
#endif
    // chunk 719 (row 0x004FF750): Ego_r.pdb ?Create@CThingAICreature@@SIPAV1@JABVC3DVector@@JABVCThingAICreatureInit@@@Z (retail
    // 0x00833800), ?AutoSetupSexuality@CThingAICreature@@QAEXM@Z (0x008330D0) and FableWin's inline
    // ?SetAsAllowedToFollowHero@CThingAICreature@@QAEX_N@Z (emitted beside the CWorldMap TU's statics in FableWin; retail expands it:
    // bit 0 of +0x1C9, as CGameScriptInterface::EntitySetAsAllowedToFollowHero 0x0088DE90 shows).
    static CThingAICreature* __fastcall Create(long defIndex, const C3DVector& pos, long, const CThingAICreatureInit& init);   // 0x00833800
    void AutoSetupSexuality(float probabilityOfHomosexuality);           // 0x008330D0
    void SetAsAllowedToFollowHero(bool allowed) { AllowedToFollowHero = allowed; }
#ifdef FABLE_RETAIL_CTHINGAICREATURE_IS_ALLOWED_TO_FOLLOW
    // Original FableWin02496dd0 and native006d4ebc: existing original flag.
    bool IsAllowedToFollowHero()const{return AllowedToFollowHero;}
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_REQUIRESAUTOPLACEMENT
    // Opt-in (row 0x0065935E): ?RequiresAutoPlacement@CThingAICreature@@QAE_NXZ, Ego_r.pdb, FableWin.pdb, Ego_d.pdb. Declaration only: no layout change.
    bool RequiresAutoPlacement();                                        // 0x00833710
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_INITCREATUREPOSITION
    // Opt-in (row 0x006D5AC0): Ego_r.pdb / FableWin.pdb ?InitCreaturePosition@CThingAICreature@@QAEXXZ, out of line. Declaration only.
    void InitCreaturePosition();                                         // 0x006D5AC0
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_SCRIPTPRIORITY
    // Nested opt-in (chunk 1010b, row 0x0089B5B0 StartScriptingEntity): Ego_r.pdb
    // ?GetCurrentStateGroupScriptPriority@CThingAICreature@@QBE?AW4EScriptAIPriority@@XZ, out of line in retail at 0x006D5AD0
    // (`mov ecx,[ecx+1A8h] ; jmp 0x0088B760` = CAIBrain::GetCurrentStateGroupScriptPriority; landing 2026-11-04x label). Declaration only.
    EScriptAIPriority GetCurrentStateGroupScriptPriority() const;        // 0x006D5AD0
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_INFORMATION
    // Nested opt-in (chunk 867, row 0x0064BFBA NPlayerGui::CDrawHighlightingTargetingCursor::Draw): FableWin.pdb
    // ?GetHasInformation@CThingAICreature@@QBE_NXZ, out of line at 0x008300D0 (`mov al,[ecx+1C8h] ; shr al,2 ; and al,1`: bit 2 of
    // +0x1C8 = HasInformation below, the bit the landed SetHasInformation 0x00830EB0 writes; the manifest's "CTCPhysicsStandard::
    // CanCollideWithLandscape" there is a propagated label of a byte-identical getter). Declaration only.
    bool GetHasInformation() const;                                      // 0x008300D0
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_CONTINUEAIWITHINFORMATION_ONE
    bool GetContinueAIWithInformation() const;                           // 0x00830100 ?GetContinueAIWithInformation@CThingAICreature@@QBE_NXZ (both PDBs)
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_IMMUNETOATTACK
    // Nested opt-in (chunk 854, row 0x00924C70 CAIStateGroup_KrakenAttack::Update): FableWin.pdb ?SetAsImmuneToAttack@CThingAICreature@@QAEX_N@Z
    // (Ego_r.pdb has the ?IsImmuneToAttack@..QBE_NXZ twin), inline in retail: `or cl,40h` on +0x1C8 = bit 6 ImmuneToAttack below.
    void SetAsImmuneToAttack(bool immune) { ImmuneToAttack = immune; }
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_ISIMMUNETOATTACK
    // NF67 opt-in (round 7, row 0x00869020 CHitParameters::SetAsModifiedByArmour): FableWin.pdb ?IsImmuneToAttack@CThingAICreature@@QBE_NXZ,
    // inline in retail (0x00869120 `test byte ptr [esi+1C8h],40h` = bit 6 ImmuneToAttack below, after the CClass type test `cmp byte ptr
    // [esi+10h],1`). Body only, no layout change.
    bool IsImmuneToAttack() const { return ImmuneToAttack; }
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_ISAISUSPENDED
    // Opt-in (account C, 2026-12-25, row 0x0096FCD0 CAIStateGroup_SummonerLightningAttack::Update): FableWin.pdb / Ego_d.pdb ?IsAISuspended@CThingAICreature@@QBE_NXZ,
    // inline in retail (bit 1 of +0x1C8 = AISuspended below). Body only, no layout change.
    bool IsAISuspended() const { return AISuspended; }
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_ONCREATE
    // Add-only opt-in (row 0x00833A70): Ego_r.pdb / FableWin.pdb ?OnCreate@CThingAICreature@@MAE_NXZ, the CThingCreatureBase override. Declaration only.
protected:
    virtual bool OnCreate();
public:
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_INITFROMDEF
    // Nested opt-in (agentNF12, 2026-11-11, row 0x008338D0): Ego_r.pdb / FableWin.pdb ?InitialiseFromDef@CThingAICreature@@IAEXXZ (protected)
    // and ?InitialiseMovementSpeeds@CThingAICreature@@QAEXXZ (retail 0x00830DD0, out of line). Needs FABLE_RETAIL_CTHINGAICREATURE_LEVELSCRIPT
    // (OverridingBrainName) for the speed members it names. Declarations only.
    void InitialiseMovementSpeeds();                                     // 0x00830DD0
protected:
    void InitialiseFromDef();                                            // 0x008338D0
public:
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_SETNEWBRAIN
    // Retail opt-in (chunk 794, row 0x0079ACC0 CTCSummonSpell::CreateMinion): Ego_r.pdb / FableWin.pdb
    // ?SetNewBrain@CThingAICreature@@QAEXV?$CDefPointer@$$CBVCBrainDef@@@@@Z (retail 0x00833010, out of line; the CDefPointer is passed by
    // value: `push ecx ; mov ecx,esp ; mov [ecx],eax ; inc [eax+4]`). Declaration only: no layout change.
    void SetNewBrain(CDefPointer<const CBrainDef> brain);                // 0x00833010
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_WORLDUPDATEBULLETTIME
    // Opt-in (agent BEH33, 2026-12-07, row 0x0082FD90): Ego_r.pdb 0x00536B40 / FableWin.pdb 0x01D727E0
    // ?WorldUpdateBulletTime@CThingAICreature@@UAEXXZ, the CThing slot-20 override (needs a CThing branch that declares slot 20, e.g.
    // FABLE_RETAIL_CTHING_LOADSINGLE + _DRAWABLE). Declaration only: an override adds no slot and no layout.
    virtual void WorldUpdateBulletTime();                                // 0x0082FD90
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_WORLDUPDATE
    // Opt-in (agent BEH32, 2026-12-06, row 0x00834760): Ego_r.pdb 0x0053AE60 / FableWin.pdb 0x01D72860 ?WorldUpdate@CThingAICreature@@UAE_NXZ
    // (the CThing slot-19 override, retail 0x00834760) and Ego_r.pdb 0x00539C40 / FableWin.pdb 0x01D72BF0 ?UpdateMovement@CThingAICreature@@IAEXM@Z
    // (protected, out of line at 0x008326A0). Declarations only: an override adds no slot and no layout.
    virtual bool WorldUpdate();                                          // 0x00834760
protected:
    void UpdateMovement(float distanceToCamera);                         // 0x008326A0
public:
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_WIFE_QUERIES
    // Overlay opt-in (wfD4, row 0x006D1E30 CTCWife::FrameUpdate): Ego_r.pdb 0x00536F40 / FableWin.pdb 0x01D731C0
    // ?IsBrainUpdateZoneActiveThisFrame@CThingAICreature@@QBE_NXZ, out of line in retail at 0x00830130 (`mov ecx,[ecx+1A8h] ; jmp 0x0088B810`,
    // called at 0x006D1EB7), and Ego_r / FableWin ?IsCourtable@CThingAICreature@@QBE_NXZ, inline in retail (`test byte ptr [ebx+1C9h],8`
    // = CanBeCourted bit 3, 0x006D275C). Declaration / accessor only: no layout change.
    bool IsBrainUpdateZoneActiveThisFrame() const;                       // 0x00830130
    bool IsCourtable() const;                                            // inline: CanBeCourted (body after the class)
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_MESSAGERANGE
    // Nested opt-in (chunk 765, row 0x006AF270 CMessageEventFilter_CanBeHeard::operator()): Ego_r.pdb / FableWin.pdb
    // ?IsMessageEventWithinSightRange@CThingAICreature@@QBE_NABVCMessageEvent@@@Z (0x00833230) and
    // ?IsMessageEventWithinHearingRange@CThingAICreature@@QBE_NABVCMessageEvent@@@Z (0x008332E0), out of line in retail (the message
    // filters CanBeSeenOrHeard 0x006AF220 / CanBeSeen 0x006AF260 / CanBeHeard 0x006AF270 call them). Declarations only.
    bool IsMessageEventWithinSightRange(const CMessageEvent& event) const;     // 0x00833230
    bool IsMessageEventWithinHearingRange(const CMessageEvent& event) const;   // 0x008332E0
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_SLEEPTIMES
    // Retail opt-in (chunk 2026, rows 0x0092DA20 CAIStateGroup_MinionSleep::Update / its inline IsInSleepTime 0x0092C520): Ego_r.pdb /
    // FableWin.pdb ?GetSleepTimes@CThingAICreature@@QBEXAAJ0@Z (public const, two long& outs; out of line in retail at 0x00833390,
    // `push <&end> ; push <&start> ; mov ecx,<creature> ; call`). Declaration only: no layout change.
    void GetSleepTimes(long& start, long& end) const;                    // 0x00833390
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_SPOUSE
    // Retail opt-in (acctC wfA1, row 0x00682810 CTCCreatureOpinionOfHero::InformOfDeed): FableWin.pdb
    // ?GetSpouseCreature@CThingAICreature@@QBEPAV1@XZ and ?IsCourtable@CThingAICreature@@QBE_NXZ, inline in retail (`lea edi,[ebp+188h]`
    // then GetPItem 0x00A01B50, 0x00682E65; `test byte ptr [ebp+1C9h],8` = CanBeCourted, 0x00682F24). Needs FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
    // + _SAVE (SpouseCreature +0x188). Bodies only, no layout change.
public:
    CThingAICreature* GetSpouseCreature() const { return SpouseCreature.Get(); }
    bool IsCourtable() const { return CanBeCourted; }
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
    // Nested opt-in (chunk 760, row 0x00946400 CAIStateGroup_PrepareMeal::IsRunnable): Ego_r.pdb HomeBuilding
    // (CIntelligentPointer<CThingBuilding>, retail +0x168: `lea ecx,[eax+168h] ; call 0x00A01B50`) and FableWin.pdb
    // ?GetHomeBuilding@CThingAICreature@@QBEPAVCThingBuilding@@XZ (inline in retail). Needs FABLE_RETAIL_CINTELLIGENTPOINTER.
#ifdef FABLE_RETAIL_CTCWIFE_MARRY
    void SetHomeBuilding(CThingBuilding*);
    void SetWorkBuilding(CThingBuilding* thing){WorkBuilding=thing;}
#endif
    CThingBuilding* GetHomeBuilding() const;                            // body in the includer once CThingBuilding is complete
#ifdef FABLE_RETAIL_CTHINGAICREATURE_RELATIONS
    // Retail opt-in (chunk 879, row 0x00502E90 CWorldMap::PopulateRegionWithVillagers; re-based by agent wfE10): Ego_r.pdb / FableWin.pdb
    // ?SetHomeBuilding@CThingAICreature@@QAEXPAVCThingBuilding@@@Z, ?SetWorkBuilding@..QAEXPAVCThingBuilding@@@Z,
    // ?SetFatherCreature@CThingAICreature@@QAEXPAV1@@Z, ?SetMotherCreature@..QAEXPAV1@@Z, ?SetSpouseCreature@..QAEXPAV1@@Z: inline bodies
    // (the member assigned from a CIntelligentPointer temporary; retail expands SetHomeBuilding at 0x005052AC and keeps the out-of-line
    // COMDATs 0x00512210 / 0x00512260 / 0x005122B0 / 0x00512300 / 0x00512350 for the other sites) and FableWin.pdb's inline
    // ?GetSpouseCreature@ / ?GetFatherCreature@ / ?GetMotherCreature@CThingAICreature@@QBEPAV1@XZ. Needs FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
    // and FABLE_RETAIL_CTHINGAICREATURE_SAVE (the members). No layout change.
#ifndef FABLE_RETAIL_CTCWIFE_MARRY
    void SetHomeBuilding(CThingBuilding* building) { HomeBuilding = CIntelligentPointer<CThingBuilding>(building); }
    void SetWorkBuilding(CThingBuilding* building) { WorkBuilding = CIntelligentPointer<CThingBuilding>(building); }
#endif
    void SetFatherCreature(CThingAICreature* creature) { FatherCreature = CIntelligentPointer<CThingAICreature>(creature); }
    void SetMotherCreature(CThingAICreature* creature) { MotherCreature = CIntelligentPointer<CThingAICreature>(creature); }
    void SetSpouseCreature(CThingAICreature* creature) { SpouseCreature = CIntelligentPointer<CThingAICreature>(creature); }
    CThingAICreature* GetFatherCreature() const { return FatherCreature.Get(); }
    CThingAICreature* GetMotherCreature() const { return MotherCreature.Get(); }
    CThingAICreature* GetSpouseCreature() const { return SpouseCreature.Get(); }
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_SAVE
    // Retail opt-in (chunk 794, row 0x008304A0 CThingAICreature::Save): Ego_r.pdb / FableWin.pdb ?Save@CThingAICreature@@UAEXAAVCCharString@@@Z
    // (public virtual; it calls ?Save@CThingCreatureBase@@UAEXAAVCCharString@@@Z 0x00661A60 by name). The Ego_r.pdb members after
    // HomeBuilding keep their order and sizes in retail: WorkBuilding / FatherCreature / MotherCreature / SpouseCreature
    // (CIntelligentPointer<CThingBuilding|CThingAICreature>, 8 bytes each) at +0x170 / +0x178 / +0x180 / +0x188 and
    // OverridingBrainName (CCharString) at +0x190 -- Save reads them at exactly those offsets (`lea esi,[ebp+170h] ; call 0x00A01B50`,
    // ..., `mov ecx,[ebp+190h]`), the generated default branch below lists the same offsets from the PDB. No size change.
    virtual void Save(CCharString& out);                                // 0x008304A0
#ifdef FABLE_RETAIL_CTHINGAICREATURE_WORKBUILDING
    // Nested opt-in (chunk 794, row 0x006C6040 CTCHeroOpinionDeedLog::InformRelevantThingsOfDeed): FableWin.pdb
    // ?GetWorkBuilding@CThingAICreature@@QBEPAVCThingBuilding@@XZ, inline in retail (`lea ecx,[esi+170h] ; call 0x00A01B50`).
    // Body in the includer once CThingBuilding is complete, like GetHomeBuilding.
    CThingBuilding* GetWorkBuilding() const;
#ifdef FABLE_RETAIL_CTHINGAICREATURE_PEEKWORKBUILDING
    // Original debug 02032620 and native 0090bbfa: WorkBuilding.Get().
    const CThingBuilding* PeekWorkBuilding() const;
#endif
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_LEVELSCRIPT
    // Nested opt-in (chunk 796, row 0x008315C0): Ego_r.pdb / FableWin.pdb ?ConstructFromLevelScript@CThingAICreature@@UAE_NPBD@Z (vtable
    // 0x0127293C slot 4, public virtual) and the nested CRelationshipsInit (Ego_r.pdb: five unsigned __int64 UIDs, sizeof 0x28;
    // ??0CRelationshipsInit@CThingAICreature@@QAE@XZ inline: retail `new(0x28)` then ten zero dword stores) held in
    // RelationshipsInit (CCountedPointer<CRelationshipsInit>, +0x160; Reset out of line at 0x00834D30,
    // ?Reset@?$CCountedPointer@VCRelationshipsInit@CThingAICreature@@@@QAEXPAVCRelationshipsInit@CThingAICreature@@@Z).
    // Same offsets as the opaque pad it replaces: no layout change.
    class CRelationshipsInit {
    public:
        unsigned __int64 HomeBuildingUID;                                // +0x00
        unsigned __int64 WorkBuildingUID;                                // +0x08
        unsigned __int64 FatherCreatureUID;                              // +0x10
        unsigned __int64 MotherCreatureUID;                              // +0x18
        unsigned __int64 SpouseCreatureUID;                              // +0x20
        CRelationshipsInit() : HomeBuildingUID(0), WorkBuildingUID(0), FatherCreatureUID(0), MotherCreatureUID(0), SpouseCreatureUID(0) { }
    };
    virtual bool ConstructFromLevelScript(const char* script);          // 0x008315C0
#ifdef FABLE_RETAIL_CTHINGAICREATURE_SERIALISEGAMESTATE
    // Original Ego_r 0x00537E70, FableWin 0x01D6DD30 and native vtable slot 3.
    virtual bool SerialiseGameState(class CPersistContext& context);            // 0x00830FE0
#endif
private:
    CCountedPointer<CRelationshipsInit> RelationshipsInit;               // +0x160
#else
private:
    unsigned char _pad_0x160[0x8];                                       // +0x160 RelationshipsInit (opaque)
#endif
    CIntelligentPointer<CThingBuilding> HomeBuilding;                    // +0x168
    CIntelligentPointer<CThingBuilding> WorkBuilding;                    // +0x170
    CIntelligentPointer<CThingAICreature> FatherCreature;                // +0x178
    CIntelligentPointer<CThingAICreature> MotherCreature;                // +0x180
    CIntelligentPointer<CThingAICreature> SpouseCreature;                // +0x188
    CCharString OverridingBrainName;                                     // +0x190
#ifdef FABLE_RETAIL_CTHINGAICREATURE_DEBUGRENDER
    // Nested opt-in (chunk 801, row 0x00833C00): Ego_r.pdb / FableWin.pdb
    // ?DrawPreparePrimitivesForRendering@CThingAICreature@@UAE_NABVCEnginePrimitivePrepareInfo@@@Z (vtable 0x0127293C slot 36, public
    // virtual; it calls the CThingCreatureBase one 0x00663C40 first) and the Ego_r.pdb members DebugRenderHandles
    // (list<CEnginePrimitiveHandle>, retail +0x194: `lea edi,[esi+194h]` then clear 0x00834F90), MoodSprite / MoodSpriteCounter
    // (+0x198 / +0x19C), PCurrentBrainOutput (+0x1A0, opaque) and PBrain (CCountedPointer<CAIBrain>, +0x1A8: `cmp [esi+1A8h],0`
    // then `mov ecx,[esi+1A8h] ; call 0x0088B7E0`). The offsets agree with the landed ~CThingAICreature 0x008320C0. No size change.
    // Needs FABLE_RETAIL_STLP_LIST (back()); the includes above bring the list, CCountedPointer and CEnginePrimitiveHandle (whose
    // retail branch needs FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE).
public:
    virtual bool DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info);   // 0x00833C00
#ifdef FABLE_RETAIL_PERCEIVE_DEBUG_PASS32
    // FableWin 0258CCF0 returns the original list reference. Retail uses the list at +0x194.
    std::list<CEnginePrimitiveHandle>& GetDebugRenderHandles() { return DebugRenderHandles; }
#endif
private:
    std::list<CEnginePrimitiveHandle> DebugRenderHandles;                // +0x194
    unsigned long MoodSprite;                                            // +0x198
    unsigned long MoodSpriteCounter;                                     // +0x19C
#ifdef FABLE_RETAIL_AI_CREATURE_UPDATE_PASS29
protected:
    bool UpdateAI(bool brain_updated,const class CBrainOutput& brain_output,C3DVector& to_pos);
    void UpdateAITurning(const C3DVector& desired_movement_vector);
private:
    CCountedPointer<CBrainOutput> PCurrentBrainOutput;
#else
    unsigned char _pad_0x1a0[0x8];
#endif                                       // +0x1A0 PCurrentBrainOutput (opaque)
    CCountedPointer<CAIBrain> PBrain;                                    // +0x1A8
    unsigned char _pad_0x1b0[0x18];                                      // +0x1B0 WFTimeLastDamaged .. MaxFlyingSpeed (opaque)
#else
#ifdef FABLE_RETAIL_CTHINGAICREATURE_INITFROMDEF
    // The Ego_r.pdb members after DebugRenderHandles .. PBrain (opaque here) in order and spelling: WFTimeLastDamaged,
    // VillageTaskPerforming, then the four speeds InitialiseFromDef stores at +0x1B8 / +0x1BC / +0x1C0 / +0x1C4 (0x008338E0..0x0083390A;
    // Ego_r +488..+500, 0x30 higher). Same offsets as the pad it names.
    unsigned char _pad_0x194[0x1c];                                      // +0x194 DebugRenderHandles .. PBrain (opaque)
    float WFTimeLastDamaged;                                             // +0x1B0
    class CVillageTask* VillageTaskPerforming;                           // +0x1B4
    float MaxWalkingSpeed;                                               // +0x1B8
    float MaxJoggingSpeed;                                               // +0x1BC
    float MaxRunningSpeed;                                               // +0x1C0
    float MaxFlyingSpeed;                                                // +0x1C4
#else
    unsigned char _pad_0x194[0x34];                                      // +0x194 DebugRenderHandles .. MaxFlyingSpeed (opaque)
#endif
#endif
#else
private:
    unsigned char _pad_0x160[0x8];                                       // +0x160 RelationshipsInit (opaque)
    CIntelligentPointer<CThingBuilding> HomeBuilding;                    // +0x168
    unsigned char _pad_0x170[0x58];                                      // +0x170 .. MaxFlyingSpeed (Ego_r.pdb members, opaque)
#endif
#else
private:
#ifdef FABLE_RETAIL_CTHINGAICREATURE_TYPED_MEMBERS
    // Opt-in (account C, 2026-12-26, rows 0x00831F80 / 0x008320C0): the members of both PDBs with their types, at the retail offsets the
    // constructor and the destructor read. Same size as the opaque bytes. Not with FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING.
    class CRelationshipsInit;
    CCountedPointer<CRelationshipsInit> RelationshipsInit;               // +0x160
    CIntelligentPointer<CThingBuilding> HomeBuilding;                    // +0x168
    CIntelligentPointer<CThingBuilding> WorkBuilding;                    // +0x170
    CIntelligentPointer<CThingAICreature> FatherCreature;                // +0x178
    CIntelligentPointer<CThingAICreature> MotherCreature;                // +0x180
    CIntelligentPointer<CThingAICreature> SpouseCreature;                // +0x188
    CCharString OverridingBrainName;                                     // +0x190
    std::list<CEnginePrimitiveHandle> DebugRenderHandles;                // +0x194
    unsigned long MoodSprite;                                            // +0x198
    unsigned long MoodSpriteCounter;                                     // +0x19C
    CCountedPointer<CBrainOutput> PCurrentBrainOutput;                   // +0x1A0
    CCountedPointer<CAIBrain> PBrain;                                    // +0x1A8
    float WFTimeLastDamaged;                                             // +0x1B0
    CVillageTask* VillageTaskPerforming;                                 // +0x1B4
    float MaxWalkingSpeed;                                               // +0x1B8
    float MaxJoggingSpeed;                                               // +0x1BC
    float MaxRunningSpeed;                                               // +0x1C0
    float MaxFlyingSpeed;                                                // +0x1C4
#else
    unsigned char _pad_0x160[0x68];                                      // +0x160 RelationshipsInit .. MaxFlyingSpeed (Ego_r.pdb members, opaque)
#endif
#endif
    bool PerformingVillageTaskFlag:1, AISuspended:1, HasInformation:1, WanderWithInformation:1,
        WaveWithInformation:1, ContinueAIWithInformation:1, ImmuneToAttack:1, EnableCreatureAutoPlacing:1;   // +0x1C8 (Ego_r 0x1F8)
    bool AllowedToFollowHero:1, RegionFollowingOverriddenFromScript:1, RespondingToFollowAndWait:1,
        CanBeCourted:1, CanBeMarried:1;                                  // +0x1C9 (Ego_r 0x1F9; CanBeCourted bit 3 / CanBeMarried bit 4 landed)
#ifdef FABLE_RETAIL_CTHINGAICREATURE_SUSPENDERS
    // Opt-in (hand4b w24, row 0x00834530 CombatStressTestDebug): Ego_r.pdb CThingAICreature::Suspenders, STLport set<void*> at retail
    // +0x1CC (header +0x1CC, _M_node_count +0x1D0, as the landed SuspendAI 0x00833A10 / OnCreate 0x00833A70 read it), and Ego_r.pdb
    // ?SuspendAI@CThingAICreature@@QAEX_NPAX@Z with its body visible: retail expands it in that row (0x00834539..0x00834570: the
    // set's insert_unique 0x00835560, then AISuspended = size != 0 in the +0x1C8 bitfield byte); its out-of-line copy is the landed
    // 0x00833A10 (insert_unique 0x00835560 / erase 0x00835960, then the same flag store). Same size as the opaque pad it replaces.
    unsigned char _pad_0x1ca[0x2];                                       // +0x1CA
public:
    std::set<void*> Suspenders;                                          // +0x1CC
    void SuspendAI(bool suspend, void* suspender)
    {
        if (suspend)
            Suspenders.insert(suspender);
        else
            Suspenders.erase(suspender);
        AISuspended = !Suspenders.empty();
    }
private:
#else
    unsigned char _pad_0x1ca[0xe];                                       // +0x1CA Suspenders (opaque)
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals the declarations above lack, declaration only (no layout change; the
    // vtable already exists). Slots from the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots;
    // spellings from the Ego_r / FableWin name sets.
public:
    virtual bool IsEntitySerialisable() const;  // slot 22, 0x00835900
public:
    virtual bool DrawIsDisplayingInformation() const;  // slot 33, 0x0082FE90
public:
    virtual bool IsAffectedByDamage() const;  // slot 47, 0x00835910
protected:
    virtual bool IsNewAttackerGreaterThreat(CThingCreatureBase const &, CThingCreatureBase const &) const;  // slot 74, 0x00830110
public:
    virtual bool IsControlled() const;  // slot 76, 0x00835950
public:
    virtual bool IsPlayerCharacter() const;  // slot 77, 0x00835940
public:
    virtual bool IsToUnsheatheItemsAfterCutscenes() const;  // slot 88, 0x00835930
public:
    virtual bool FeelsGravity() const;  // slot 91, 0x00835920
public:
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_VSLOTS2
// agentFAM04 (2026-11-11): retail CThingAICreature overrides (TLC vtable 0x0127293C slots aligned with the Xbox 360 Test
// PDB order; Ego_r.pdb / FableWin.pdb spellings). Declarations only (no layout change).
protected:
    virtual void OnSetInLimbo(bool);                                     // slot 14, 0x008337B0
public:
    virtual void SetPositionUsingBrain();                                // slot 45, 0x00830350
    virtual unsigned long GetProperties() const;                         // slot 48, 0x00830140
    virtual float GetMaxPushingSpeed(const C3DVector&) const;            // slot 78, 0x00830310
    virtual float GetMaxFlyingSpeed(const C3DVector&) const;             // slot 83, 0x00830090
    virtual float GetMaxHoverSpeedSlow(const C3DVector&) const;          // slot 84, 0x008300A0
    virtual float GetMaxHoverSpeedMedium(const C3DVector&) const;        // slot 85, 0x008300B0
    virtual float GetMaxHoverSpeedFast(const C3DVector&) const;          // slot 86, 0x008300C0
    virtual float GetMaxAcceleration() const;                            // slot 87, 0x00830300
protected:
    virtual const class CEngineGraphic* GetCurrentGraphic() const;       // slot 90, 0x00830250
public:
    virtual float GetFOV() const;                                        // slot 92, 0x008302F0
public:
#endif // FABLE_RETAIL_CTHINGAICREATURE_VSLOTS2
#ifdef FABLE_RETAIL_CTHINGAICREATURE_REGIONLOAD
public:
    // Opt-in (wfE11, row 0x004A3740 CWorld::UpdateRegionLoad): Ego_r.pdb / FableWin.pdb ?ForceAIReset@CThingAICreature@@QAEXXZ (0x006D5AB0, called
    // 0x004A4BD8) and FableWin.pdb ?IsRegionFollowingOverriddenFromScript@CThingAICreature@@QBE_NXZ (inline: `test byte [esi+1C9h],2`, 0x004A4C4A).
    void ForceAIReset();                                                 // 0x006D5AB0
    bool IsRegionFollowingOverriddenFromScript() const { return RegionFollowingOverriddenFromScript; }
#endif // FABLE_RETAIL_CTHINGAICREATURE_REGIONLOAD
#ifdef FABLE_RETAIL_CTHINGAICREATURE_GETHASINFORMATION_DECL
public:
    bool GetHasInformation() const;
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_FORCEAIRESET_DECL
public:
    void ForceAIReset();
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_GETWANDERWITHINFORMATION_DECL
public:
    bool GetWanderWithInformation() const;
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_GETWAVEWITHINFORMATION_DECL
public:
    bool GetWaveWithInformation() const;
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_GETCURRENTSTATEGROUPTYPE_DECL
public:
    EAIStateGroupType GetCurrentStateGroupType() const;
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_OVERRIDES
    // Opt-in (account C, 2026-12-26, rows 0x00831F80 / 0x008320C0): the whole class table 0x0127293C (93 slots), with
    // FABLE_RETAIL_CTHING_ORIGINAL_VTABLE (slots 90, 91, 92) and FABLE_RETAIL_CTHINGAICREATURE_ONCOLLISION (slot 41). Slots from Fable.exe,
    // spellings and access from both PDBs. Declarations only, no layout change. Not with _VSLOTS / _VSLOTS2.
public:
    virtual ~CThingAICreature();                                         // 0x008320C0 (written in both PDBs, public)
    virtual void Save(CCharString&);                                                                 // slot 2, 0x008304A0
    virtual bool SerialiseGameState(class CPersistContext&);                                         // slot 3, 0x00830FE0
    virtual bool ConstructFromLevelScript(const char*);                                              // slot 4, 0x008315C0
    virtual void InitialActivate();                                                                  // slot 9, 0x00832260
    virtual void OnDie();                                                                            // slot 11, 0x00832E60
    virtual void OnKill();                                                                           // slot 12, 0x00830D80
    virtual bool WorldUpdate();                                                                      // slot 19, 0x00834760
    virtual void WorldUpdateBulletTime();                                                            // slot 20, 0x0082FD90
    virtual bool IsEntitySerialisable() const;                                                       // slot 22, 0x00835900
    virtual bool DrawGetEditDrawInfo(float, class CEditEngineDrawInfo*) const;                       // slot 25, 0x00830150
    virtual bool DrawIsDisplayingInformation() const;                                                // slot 33, 0x0082FE90
    virtual bool DrawGetThingDisplayInformation(class CThingDrawInformation*) const;                 // slot 34, 0x00830CB0
    virtual bool DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&);              // slot 36, 0x00833C00
    virtual void OnNonKillingLevelUnload();                                                          // slot 42, 0x0082FE00
    virtual void OnLevelUnload();                                                                    // slot 43, 0x00833BA0
    virtual void SetPositionUsingBrain();                                                            // slot 45, 0x00830350
    virtual bool IsAffectedByDamage() const;                                                         // slot 47, 0x00835910
    virtual unsigned long GetProperties() const;                                                     // slot 48, 0x00830140
    virtual void OnHit(class CHitParameters&);                                                       // slot 65, 0x008329B0
    virtual bool IsControlled() const;                                                               // slot 76, 0x00835950
    virtual bool IsPlayerCharacter() const;                                                          // slot 77, 0x00835940
    virtual float GetMaxPushingSpeed(const C3DVector&) const;                                        // slot 78, 0x00830310
    virtual float GetMaxWalkingSpeed(const C3DVector&) const;                                        // slot 79, 0x00830000
    virtual float GetMaxJoggingSpeed(const C3DVector&) const;                                        // slot 80, 0x0082FF70
    virtual float GetMaxRunningSpeed(const C3DVector&) const;                                        // slot 81, 0x0082FED0
    virtual float GetMaxSprintingSpeed(const C3DVector&) const;                                      // slot 82, 0x0082FF60
    virtual float GetMaxFlyingSpeed(const C3DVector&) const;                                         // slot 83, 0x00830090
    virtual float GetMaxHoverSpeedSlow(const C3DVector&) const;                                      // slot 84, 0x008300A0
    virtual float GetMaxHoverSpeedMedium(const C3DVector&) const;                                    // slot 85, 0x008300B0
    virtual float GetMaxHoverSpeedFast(const C3DVector&) const;                                      // slot 86, 0x008300C0
    virtual float GetMaxAcceleration() const;                                                        // slot 87, 0x00830300
    virtual bool IsToUnsheatheItemsAfterCutscenes() const;                                           // slot 88, 0x00835930
protected:
    virtual bool OnCreate();                                                                         // slot 8, 0x00833A70
    virtual void OnSetInLimbo(bool);                                                                 // slot 14, 0x008337B0
    virtual bool AnimExists(const CCharString&, bool) const;                                         // slot 73, 0x00830F20
    virtual bool IsNewAttackerGreaterThreat(const CThingCreatureBase&, const CThingCreatureBase&) const; // slot 74, 0x00830110
public:
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_CONSTRUCT
    // Opt-in (account C, 2026-12-26, row 0x00830360): both PDBs ?ConstructFromParams@CThingAICreature@@IAE_NJABVC3DVector@@JABVCThingAICreatureInit@@@Z,
    // protected. Declaration only.
protected:
    bool ConstructFromParams(long defIndex, const C3DVector& position, long creationType, const CThingAICreatureInit& init);   // 0x00830360
public:
#endif
};
#ifdef FABLE_RETAIL_CTHINGAICREATURE_WIFE_QUERIES
inline bool CThingAICreature::IsCourtable() const { return CanBeCourted; }
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_BUILDING_GETTERS_PASS26
#include "engine/CThingBuilding.h"
// FableWin 01C9F450 / 01C9F470. Native getters use +0x168 / +0x170 and tailcall GetPItem.
inline CThingBuilding* CThingAICreature::GetHomeBuilding() const { return HomeBuilding.Get(); }
inline CThingBuilding* CThingAICreature::GetWorkBuilding() const { return WorkBuilding.Get(); }
#endif
FABLE_STATIC_ASSERT_AT(287, sizeof(CThingAICreature) == 0x1d8);
#else
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CThingAICreature = 0x210.
// Container layout: retail STLport 4.6 (list 4, vector/map/set/string/CArray 0xc, deque 0x28, CVectorMap 0x10, bases from Fable.exe RTTI): sizeof CThingAICreature = 0x1d8.
// Retail evidence: 1 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

class CAIBrain;
class CBrainOutput;
class CCPPointerInfo;
class CCharStringData;
struct CRelationshipsInit;
struct CVillageTask;

#pragma pack(push, 1)
class CThingAICreature {
public:
    void*               __vftable;                           // +0x00 vptr, or first dword of a flattened base subobject
    unsigned char       _pad_0x04[0x4];                      // +0x04
    unsigned char       _pad_0x08[0x4];                      // +0x08
    unsigned char       _pad_0x0c[0x4];                      // +0x0c
    unsigned char       _pad_0x10[0x1];                      // +0x10
    unsigned char       _pad_0x11[0x7];                      // +0x11
    unsigned char       _pad_0x18[0x4];                      // +0x18
    unsigned char       _pad_0x1c[0x4];                      // +0x1c
    unsigned char       _pad_0x20[0x38];                     // +0x20
    unsigned char       _pad_0x58[0x4];                      // +0x58
    unsigned char       _pad_0x5c[0x4];                      // +0x5c
    unsigned char       _pad_0x60[0x4];                      // +0x60
    unsigned char       _pad_0x64[0x4];                      // +0x64
    unsigned char       _pad_0x68[0x4];                      // +0x68
    unsigned char       _pad_0x6c[0x4];                      // +0x6c
    unsigned char       _pad_0x70[0x4];                      // +0x70
    unsigned char       _pad_0x74[0x4];                      // +0x74
    unsigned char       _pad_0x78[0x4];                      // +0x78
    unsigned char       _pad_0x7c[0x4];                      // +0x7c
    unsigned char       _pad_0x80[0x4];                      // +0x80
    unsigned char       _pad_0x84[0x4];                      // +0x84
    unsigned char       _pad_0x88[0x4];                      // +0x88
    unsigned char       _pad_0x8c[0x4];                      // +0x8c
    unsigned char       _pad_0x90[0x4];                      // +0x90
    unsigned char       _pad_0x94[0x1];                      // +0x94
    unsigned char       _pad_0x95[0x7];                      // +0x95
    unsigned char       _pad_0x9c[0x4];                      // +0x9c
    unsigned char       _pad_0xa0[0x4];                      // +0xa0
    unsigned char       _pad_0xa4[0x4];                      // +0xa4
    unsigned char       _pad_0xa8[0x4];                      // +0xa8
    unsigned char       _pad_0xac[0x4];                      // +0xac
    unsigned char       _pad_0xb0[0x4];                      // +0xb0
    unsigned char       _pad_0xb4[0x4];                      // +0xb4
    unsigned char       _pad_0xb8[0x4];                      // +0xb8
    unsigned char       _pad_0xbc[0x1];                      // +0xbc
    unsigned char       _pad_0xbd[0x3];                      // +0xbd
    unsigned char       _pad_0xc0[0x4];                      // +0xc0
    unsigned char       _pad_0xc4[0x4];                      // +0xc4
    unsigned char       _pad_0xc8[0x1];                      // +0xc8
    unsigned char       _pad_0xc9[0x7];                      // +0xc9
    unsigned char       _pad_0xd0[0x4];                      // +0xd0
    unsigned char       _pad_0xd4[0xc];                      // +0xd4
    unsigned char       _pad_0xe0[0x4];                      // +0xe0
    unsigned char       _pad_0xe4[0x4];                      // +0xe4
    unsigned char       _pad_0xe8[0x4];                      // +0xe8
    unsigned char       _pad_0xec[0x4];                      // +0xec
    unsigned char       _pad_0xf0[0x4];                      // +0xf0
    unsigned char       _pad_0xf4[0x4];                      // +0xf4
    unsigned char       _pad_0xf8[0x4];                      // +0xf8
    unsigned char       _pad_0xfc[0x4];                      // +0xfc
    unsigned char       _pad_0x100[0x4];                     // +0x100
    unsigned char       _pad_0x104[0x4];                     // +0x104
    unsigned char       _pad_0x108[0x4];                     // +0x108
    unsigned char       _pad_0x10c[0x4];                     // +0x10c
    unsigned char       _pad_0x110[0x4];                     // +0x110
    unsigned char       _pad_0x114[0x4];                     // +0x114
    unsigned char       _pad_0x118[0x4];                     // +0x118
    unsigned char       _pad_0x11c[0x4];                     // +0x11c
    unsigned char       _pad_0x120[0x4];                     // +0x120
    unsigned char       _pad_0x124[0x4];                     // +0x124
    unsigned char       _pad_0x128[0x4];                     // +0x128
    unsigned char       _pad_0x12c[0x4];                     // +0x12c
    unsigned char       _pad_0x130[0x4];                     // +0x130
    unsigned char       _pad_0x134[0x4];                     // +0x134
    unsigned char       _pad_0x138[0x4];                     // +0x138
    unsigned char       _pad_0x13c[0x4];                     // +0x13c
    unsigned char       _pad_0x140[0x4];                     // +0x140
    unsigned char       _pad_0x144[0xc];                     // +0x144
    unsigned char       _pad_0x150[0x4];                     // +0x150
    unsigned char       _pad_0x154[0x4];                     // +0x154
    unsigned char       _pad_0x158[0x4];                     // +0x158
    unsigned char       _pad_0x15c[0x3];                     // +0x15c
    unsigned char       _pad_0x15f[0x1];                     // +0x15f
    CRelationshipsInit* RelationshipsInit_Data;              // +0x160 CCountedPointer<CThingAICreature::CRelationshipsInit>::Data
    CCPPointerInfo*     RelationshipsInit_Info;              // +0x164 CCountedPointer<CThingAICreature::CRelationshipsInit>::Info
    unsigned char       HomeBuilding[0x8];                   // +0x168 CIntelligentPointer<CThingBuilding>
    unsigned char       WorkBuilding[0x8];                   // +0x170 CIntelligentPointer<CThingBuilding>
    unsigned char       FatherCreature[0x8];                 // +0x178 CIntelligentPointer<CThingAICreature>
    unsigned char       MotherCreature[0x8];                 // +0x180 CIntelligentPointer<CThingAICreature>
    unsigned char       SpouseCreature[0x8];                 // +0x188 CIntelligentPointer<CThingAICreature>
    CCharStringData*    OverridingBrainName_PStringData;     // +0x190 CCharString::PStringData
    unsigned char       DebugRenderHandles[0x4];             // +0x194 list<CEnginePrimitiveHandle,std::allocator<CEnginePrimitiveHandle>_>
    unsigned long       MoodSprite;                          // +0x198
    unsigned long       MoodSpriteCounter;                   // +0x19c
    CBrainOutput*       PCurrentBrainOutput_Data;            // +0x1a0 CCountedPointer<CBrainOutput>::Data
    CCPPointerInfo*     PCurrentBrainOutput_Info;            // +0x1a4 CCountedPointer<CBrainOutput>::Info
    CAIBrain*           PBrain_Data;                         // +0x1a8 CCountedPointer<CAIBrain>::Data
    CCPPointerInfo*     PBrain_Info;                         // +0x1ac CCountedPointer<CAIBrain>::Info
    float               WFTimeLastDamaged;                   // +0x1b0
    CVillageTask*       VillageTaskPerforming;               // +0x1b4
    float               MaxWalkingSpeed;                     // +0x1b8
    float               MaxJoggingSpeed;                     // +0x1bc
    float               MaxRunningSpeed;                     // +0x1c0
    float               MaxFlyingSpeed;                      // +0x1c4
    unsigned char       EnableCreatureAutoPlacing[0x1];      // +0x1c8 bitfield group: bool:1
    unsigned char       CanBeMarried[0x1];                   // +0x1c9 bitfield group: bool:1
    unsigned char       _pad_0x1ca[0x2];                     // +0x1ca
    unsigned char       Suspenders[0xc];                     // +0x1cc set<void_*,std::less<void_*>,std::allocator<void_*>_>
#ifdef FABLE_RETAIL_CTHINGAICREATURE_PEEKPLOUDESTDETECTABLESOUND
    // Opt-in (CX1, rows 0x00911630 / 0x00933AA0 on this flat form): the declaration of the FABLE_RETAIL_CTHINGAICREATURE form above (Ego_r.pdb /
    // FableWin.pdb ?PeekPLoudestDetectableSound@CThingAICreature@@QBEPBVCThingGameObject@@XZ, retail 0x0082FEC0). Declaration only.
    const class CThingGameObject* PeekPLoudestDetectableSound() const;   // 0x0082FEC0
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_GETHASINFORMATION_DECL
public:
    bool GetHasInformation() const;
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_FORCEAIRESET_DECL
public:
    void ForceAIReset();
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_GETWANDERWITHINFORMATION_DECL
public:
    bool GetWanderWithInformation() const;
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_GETWAVEWITHINFORMATION_DECL
public:
    bool GetWaveWithInformation() const;
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_GETCURRENTSTATEGROUPTYPE_DECL
public:
    EAIStateGroupType GetCurrentStateGroupType() const;
#endif
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(409, sizeof(CThingAICreature) == 0x1d8);
FABLE_STATIC_ASSERT_AT(410, offsetof(CThingAICreature, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(411, offsetof(CThingAICreature, RelationshipsInit_Data) == 0x160);
FABLE_STATIC_ASSERT_AT(412, offsetof(CThingAICreature, RelationshipsInit_Info) == 0x164);
FABLE_STATIC_ASSERT_AT(413, offsetof(CThingAICreature, HomeBuilding) == 0x168);
FABLE_STATIC_ASSERT_AT(414, offsetof(CThingAICreature, WorkBuilding) == 0x170);
FABLE_STATIC_ASSERT_AT(415, offsetof(CThingAICreature, FatherCreature) == 0x178);
FABLE_STATIC_ASSERT_AT(416, offsetof(CThingAICreature, MotherCreature) == 0x180);
FABLE_STATIC_ASSERT_AT(417, offsetof(CThingAICreature, SpouseCreature) == 0x188);
FABLE_STATIC_ASSERT_AT(418, offsetof(CThingAICreature, OverridingBrainName_PStringData) == 0x190);
FABLE_STATIC_ASSERT_AT(419, offsetof(CThingAICreature, DebugRenderHandles) == 0x194);
FABLE_STATIC_ASSERT_AT(420, offsetof(CThingAICreature, MoodSprite) == 0x198);
FABLE_STATIC_ASSERT_AT(421, offsetof(CThingAICreature, MoodSpriteCounter) == 0x19c);
FABLE_STATIC_ASSERT_AT(422, offsetof(CThingAICreature, PCurrentBrainOutput_Data) == 0x1a0);
FABLE_STATIC_ASSERT_AT(423, offsetof(CThingAICreature, PCurrentBrainOutput_Info) == 0x1a4);
FABLE_STATIC_ASSERT_AT(424, offsetof(CThingAICreature, PBrain_Data) == 0x1a8);
FABLE_STATIC_ASSERT_AT(425, offsetof(CThingAICreature, PBrain_Info) == 0x1ac);
FABLE_STATIC_ASSERT_AT(426, offsetof(CThingAICreature, WFTimeLastDamaged) == 0x1b0);
FABLE_STATIC_ASSERT_AT(427, offsetof(CThingAICreature, VillageTaskPerforming) == 0x1b4);
FABLE_STATIC_ASSERT_AT(428, offsetof(CThingAICreature, MaxWalkingSpeed) == 0x1b8);
FABLE_STATIC_ASSERT_AT(429, offsetof(CThingAICreature, MaxJoggingSpeed) == 0x1bc);
FABLE_STATIC_ASSERT_AT(430, offsetof(CThingAICreature, MaxRunningSpeed) == 0x1c0);
FABLE_STATIC_ASSERT_AT(431, offsetof(CThingAICreature, MaxFlyingSpeed) == 0x1c4);
FABLE_STATIC_ASSERT_AT(432, offsetof(CThingAICreature, EnableCreatureAutoPlacing) == 0x1c8);
FABLE_STATIC_ASSERT_AT(433, offsetof(CThingAICreature, CanBeMarried) == 0x1c9);
FABLE_STATIC_ASSERT_AT(434, offsetof(CThingAICreature, Suspenders) == 0x1cc);

#endif // FABLE_RETAIL_CTHINGAICREATURE
#endif // FABLE_ENGINE_CTHINGAICREATURE_H
