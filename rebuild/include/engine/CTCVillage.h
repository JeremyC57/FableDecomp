#ifndef FABLE_ENGINE_CTCVILLAGE_H
#define FABLE_ENGINE_CTCVILLAGE_H
#include "fable_compiler.h"
#ifdef FABLE_RETAIL_CTCVILLAGE
// Retail opt-in (2026-11-03, chunk 719 row 0x004FF750 CreateRelevantPersonAndUpdateStats): the real base. Retail
// CTCVillage derives CTCBase (Fable.exe RTTI; the flattened default spells the base's vptr/ParentThing/flags as
// __vftable/_pad_0x04/_pad_0x08), so code that reads village->ParentThing and calls CTCVillage methods needs the
// class with its base. The members after the base are the generated ones, byte for byte at the same offsets.
#include "engine/CTCBase.h"
#ifdef FABLE_RETAIL_CTCVILLAGE_SETENEMYTOHEROSTATUS
#include "engine/EVillageStanceToHero.h"
#endif
class CThing;
// Retail (2026-11-03, chunk 720 rows 0x0065B854 AddThingToVillage / 0x00659800 CalculateSecuritySweepTasks; was FABLE_RETAIL_CTCVILLAGE_MEMBERS,
// folded into this class branch at landing): the
// container and def members typed as Ego_r.pdb types them (struct_layouts_egor.tsv; STLport 4.6 list = one node pointer, so the
// retail offsets are the ones below, as the landed siblings read them: VillageTorches +0x30 0x006592E2, CrateTasks +0x60
// 0x00659C7E), and FableWin.pdb's inline ?GetPDef@CTCVillage@@QBE?AV?$CDefPointer@$$CBVCVillageDef@@@@XZ (by value: retail's
// two add-ref copies of +0x94 at 0x0065BD59). Same offsets and sizes as the opaque members of the branch below.
#include "stlport/fable_containers.h"
#ifdef FABLE_RETAIL_CTCVILLAGE_MIRROREDCRIMES
#include "stlport/fable_map.h"
#endif
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "engine/CDefPointer.h"
#include "engine/C3DVector.h"
class CThingBuilding; class CThingAICreature; class CThingObject; class CThingTrackNode; class CThingMarker; class CVillageDef;
#ifdef FABLE_RETAIL_CTCVILLAGE_REMOVE_TASK
class CVillageTaskBase;
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_TAVERN
enum ESimBuildingProperty;                                   // MS forward enum (the row casts the value it uses)
#endif
class CVillageTaskTorch; class CVillageTaskHorn; class CVillageTaskPatrol; class CVillageTaskPickCrops;
class CVillageTaskSecuritySweep; class CVillageTaskCarryCrate;
#ifdef FABLE_RETAIL_CTCVILLAGE_PEOPLE_LIST_DTORS_SPEED_BODY
// Opt-in (rows 0x0065B598 0x0065C36E), for the people list of the village what FABLE_RETAIL_STLP_LIST_CTHING_POINTER_DTORS_SPEED_BODY of stlport/fable_containers.h is
// for list<CIntelligentPointer<CThing> >. Fidelity: scaffolding, not retail. The two bodies are the shared ~_List_base and ~list for this element, token for token; as
// explicit specialisations they are compiled in speed mode here, like their homes 0x00512890 and 0x005142E0, while the rows are size mode. ~list is forced inline so
// that a size-mode row still expands it. Use with FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE. Ends with optimize("", on), the command-line mode: a size-mode row sets its
// optimize pragma after this include.
#ifndef FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#error FABLE_RETAIL_CTCVILLAGE_PEOPLE_LIST_DTORS_SPEED_BODY needs FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#endif
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
namespace std {
template<> inline _List_base<CIntelligentPointer<CThingAICreature>, allocator<CIntelligentPointer<CThingAICreature> > >::~_List_base() { clear(); _M_node.deallocate(_M_node._M_data, 1); }
template<> FABLE_FORCEINLINE list<CIntelligentPointer<CThingAICreature>, allocator<CIntelligentPointer<CThingAICreature> > >::~list() { }
}
#endif
#pragma pack(push, 1)
class CTCVillage : public CTCBase {
#ifdef FABLE_RETAIL_VILLAGE_ADD_TORCH_PASS33
public:
    void AddTorchToVillage(CThing&);
private:
#endif
#ifdef FABLE_RETAIL_BED_GLOBAL_UPDATE_PASS29
public: void OnHeroSlept();
#endif
#ifdef FABLE_RETAIL_COOKING_POT_MEAL_PASS29
public:
    bool IsEatTime() const;
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_PEEKMARKERS_PASS27
public:
    // 00922860, FableWin: the original const list reference accessor, inline at native +70h.
    const std::list<CIntelligentPointer<CThingMarker> >& PeekVillageMarkers()const { return VillageMarkers; }
private:
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_UPDATE_TORCH_PASS27
    void UpdateTorchTasks(); // Both PDBs, private.
    template<class T> bool IsThingInTaskList(const CThing&,std::list<CCountedPointer<T> >&) const;
    template<class T> bool IsTaskTaken(const CThing&,std::list<CCountedPointer<T> >&) const;
    template<class T> void RemoveThingFromTaskList(const CThing&,std::list<CCountedPointer<T> >&) const;
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_CLEAROUTINVALIDTASKS
    // Opt-in (kit E4_CALLS_1, rows 0x0065BE32 and 0x0066106D..0x006610B5): Ego_r.pdb / FableWin.pdb ?ClearOutInvalidTasks@CTCVillage@@AAEXXZ and
    // FableWin.pdb ??$ClearOutInvalidTasks@V<task class>@@@CTCVillage@@ABEXAAV?$list@V?$CCountedPointer@...@Z, one per task list. Private;
    // declarations only, no layout change.
    void ClearOutInvalidTasks();                                         // 0x0065BE32
    template<class T> void ClearOutInvalidTasks(std::list<CCountedPointer<T> >& tasks) const;
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_PEEKCAMPFIRES_PASS26
public:const std::list<CIntelligentPointer<CThing> >& PeekVillageCampfires()const{return VillageCampfires;}
private:
#endif
#ifdef FABLE_RETAIL_HEARING
public:long GetFrameBribeEnds()const{return FrameBribeEnds;}
#endif
#if defined(FABLE_RETAIL_CTCVILLAGE_GETFRAMEBRIBEENDS) && !defined(FABLE_RETAIL_HEARING)
    // Retail opt-in (wfA1, row 0x00682810 CTCCreatureOpinionOfHero::InformOfDeed): Ego_r.pdb ?GetFrameBribeEnds@CTCVillage@@QBEJXZ,
    // inline in retail: the row reads +0xA8 into a register between the GetWorld and GetFrame calls (0x00682BE5), which the plain
    // member read does not give (`cmp eax,[esi+0A8h]` after the call). Same text as the FABLE_RETAIL_HEARING accessor above.
public:long GetFrameBribeEnds()const{return FrameBribeEnds;}
#endif
#ifdef FABLE_RETAIL_HORN_TASKS
private:void UpdateHornTasks();void RemoveThingFromAllTasks(const CThing&);
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_GAYVILLAGERS
public:
    // Retail opt-in (chunk 879, row 0x00502E90; re-based by agent wfE10): Ego_r.pdb ?GetNumberOfGayVillagers@CTCVillage@@QBEJXZ,
    // out of line in retail at 0x00658F41 (call 0x00505091). Declaration only.
    long GetNumberOfGayVillagers() const;                    // 0x00658F41
private:
#endif
public:
#ifdef FABLE_RETAIL_SECURITY_SWEEP_LIFETIMES_PASS23
    // Both original CTCVillage TPI records: public CThing& ctor and virtual dtor.
    CTCVillage(CThing&);
    virtual ~CTCVillage();
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_TAVERNTIMES
    // Retail opt-in (row 0x0065AA6F CTCVillage::IsTimeToGoToTavern): Ego_r.pdb / FableWin.pdb ?IsTavernTime@CTCVillage@@QBE_NXZ
    // (retail 0x00658C0A), ?GetTavernTimes@CTCVillage@@QBE_NAAM0@Z (retail 0x00658C5B) and
    // ?IsTimeToGoToTavern@CTCVillage@@QAE_NPAVCThingAICreature@@ABVCWorld@@_NM@Z (retail 0x0065AA6F), all out of line. Declarations only.
    bool IsTavernTime() const;                                           // 0x00658C0A
    bool GetTavernTimes(float& start, float& end) const;                 // 0x00658C5B
    bool IsTimeToGoToTavern(CThingAICreature* creature, const CWorld& world, bool run, float speed);   // 0x0065AA6F
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_SCHOOLTIMES
    // Opt-in (account C, 2026-12-26, rows 0x0090FD20 / 0x0090FDB0): Ego_r.pdb / FableWin.pdb ?GetSchoolTimes@CTCVillage@@QBE_NAAM0@Z and
    // ?IsTimeToGoToSchool@CTCVillage@@QAE_NPAVCThingAICreature@@ABVCWorld@@_N@Z, out of line; ?IsTeacherTeaching@CTCVillage@@QAE_NXZ is in
    // FableWin.pdb alone (0x02B74430), Ego_r.exe and Fable.exe expand it (0x0090FDB0 reads +0xBC). No layout change.
    bool GetSchoolTimes(float& start, float& end) const;                 // 0x00658ACB
    bool IsTimeToGoToSchool(CThingAICreature* creature, const CWorld& world, bool run);   // 0x0065A8EE
    bool IsTeacherTeaching() { return TeacherTeaching; }
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_TCI
    // Original FableWin01901440; native00488684 type34.
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType(){return TCI_VILLAGE;}
#ifdef FABLE_RETAIL_CTCVILLAGE_ISNIGHTTIME
    // Nested opt-in (NF435, row 0x00896210 CGameScriptInterface::IsSleepingTime): Ego_r.pdb / FableWin.pdb ?IsNightTime@CTCVillage@@QBE_NXZ,
    // out of line in retail at 0x00658D07 (the row's call target after the inline PeekTC<const CTCVillage>). Declaration only: no layout change.
    bool IsNightTime() const;                                            // 0x00658D07
#endif
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_ENABLE_DEF_TYPES
    void EnableVillagerDefTypes(bool,const CCharString&);
#endif
#ifdef FABLE_RETAIL_VILLAGETASK_SECURITYSWEEP_UPDATE_PASS24
    bool SetSecuritySweepTaskAsAcceptedByThing(CVillageTaskSecuritySweep&, const CThing&);
#endif
#ifdef FABLE_RETAIL_CROP_TASK_UPDATE_PASS24
    bool SetCropTaskAsAcceptedByThing(class CVillageTaskPickCrops&,const CThing&);
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_TORCHTASK
    bool SetTorchTaskAsAcceptedByThing(CVillageTaskTorch&,const CThing&);
    void SetTorchTaskAsCompleted(CIntelligentPointer<CVillageTaskTorch>);
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_HORNTASK
    // Retail opt-in (chunk Q11, row 0x00940960 CAIStateGroup_VillageTaskHorn::Update): Ego_r.pdb
    // ?SetHornTaskAsAcceptedByThing@CTCVillage@@QAE_NAAVCVillageTaskHorn@@ABVCThing@@@Z (retail 0x006584F9) and
    // ?SetHornTaskAsCompleted@CTCVillage@@QAEXV?$CIntelligentPointer@VCVillageTaskHorn@@@@@Z (retail 0x0065A00F), out of line.
    bool SetHornTaskAsAcceptedByThing(CVillageTaskHorn&,const CThing&);
    void SetHornTaskAsCompleted(CIntelligentPointer<CVillageTaskHorn>);
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_TRYTORESPAWNDEFNAMED
    CThingAICreature* TryToRespawnDefNamed(const CCharString&, const C3DVector&);   // 0x0065B349 (NF196 opt-in: Ego_r.pdb ?TryToRespawnDefNamed@CTCVillage@@QAEPAVCThingAICreature@@ABVCCharString@@ABVC3DVector@@@Z)
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_ENABLEGUARDS
    void EnableGuards(bool);   // 0x0065C45A (NF196 opt-in: Ego_r.pdb 0x0069DFE7 + FableWin.pdb 0x0216A4EB ?EnableGuards@CTCVillage@@QAEX_N@Z)
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_ISREPORTEDORUNREPORTEDCRIMEKNOWN
    bool IsReportedOrUnreportedCrimeKnown();   // 0x0065BFFA (NF196 opt-in: Ego_r.pdb 0x0069CECC + FableWin.pdb 0x0216B218 ?IsReportedOrUnreportedCrimeKnown@CTCVillage@@QAE_NXZ)
#endif
#if defined(FABLE_RETAIL_CTCWIFE_MARRY) || defined(FABLE_RETAIL_CTCVILLAGE_DETACHFROMDUMMYVILLAGER)
    void DetachFromDummyVillager(CThing*);   // 0x0065B2C4 (NF196 member-specific opt-in FABLE_RETAIL_CTCVILLAGE_DETACHFROMDUMMYVILLAGER: the declaration alone)
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_TAVERN
    // Opt-in (chunk 2020, row 0x00949AB0 CAIStateGroup_GoToPub::IsRunnable): Ego_r.pdb / FableWin.pdb ?IsTavernTime@CTCVillage@@QBE_NXZ
    // (retail 0x00658C0A, landed; called at 0x00949D1A) and FableWin.pdb
    // ?GetNearestBuildingWithProperty@CTCVillage@@QAEPAVCThingBuilding@@ABVC3DVector@@W4ESimBuildingProperty@@@Z (retail 0x00658E38, landed;
    // called at 0x00949D37). Declarations only: no layout change.
    bool IsTavernTime() const;                               // 0x00658C0A
    CThingBuilding* GetNearestBuildingWithProperty(const C3DVector& pos, ESimBuildingProperty property);   // 0x00658E38
#endif
#ifdef FABLE_RETAIL_CREATE_VILLAGER_PASS27
    long GetNextGuardTypeAndIncrement();
    long GetNumberOfGayVillagers() const;
#endif
    void AddThingToVillage(CThing& thing);                   // 0x0065B854 ?AddThingToVillage@CTCVillage@@QAEXAAVCThing@@@Z
#ifdef FABLE_RETAIL_CTCVILLAGE_ONHEROSLEPT
    // Retail opt-in (wfA1, row 0x006D0830 CTCWife::GlobalUpdate): Ego_r.pdb ?OnHeroSlept@CTCVillage@@QAEXXZ (0x0069B1A6); retail call
    // 0x006D09A9 -> 0x0065935E with ecx = the village TC (GetTC on each CThingVillage). Declaration only.
    void OnHeroSlept();                                      // 0x0065935E
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_TOGGLETORCHTYPES
    // Opt-in (row 0x00659295): ?InitialiseToggleTorchTypes@CTCVillage@@AAEXAAVCThingObject@@@Z, private. Declaration only: no layout change.
private:
    void InitialiseToggleTorchTypes(CThingObject& object);   // 0x00659295
public:
#endif
#if defined(FABLE_RETAIL_CTCVILLAGE_ONKILL) && !defined(FABLE_RETAIL_CTCVILLAGE_DTOR_CLASS)
    // Opt-in (row 0x0065B0B4): ?OnKill@CTCVillage@@UAEXXZ, class table slot 14; FABLE_RETAIL_CTCVILLAGE_DTOR_CLASS has it too. Declaration only: no layout change.
    virtual void OnKill();                                   // 0x0065B0B4
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_RESETCRIER
    // Opt-in (row 0x0065935E): ?ResetCrier@CTCVillage@@QAEXXZ. Declaration only: no layout change.
    void ResetCrier();                                       // 0x00658E73
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_FINEDIALOGUE
    // Retail opt-in (wf17, row 0x007E2A60 CTCFineDialogue::GlobalUpdate): Ego_r.pdb ?IsHeroMurderer@CTCVillage@@QAE_NXZ (0x0065A1FD),
    // ?ClearCrimes@CTCVillage@@QAEXXZ (0x0065C2D0) and ?EndSecuritySweep@CTCVillage@@QAEXXZ (0x006590BF, body `jmp 0x006590A0`: the
    // tail call to the private ?InvalidateAndClearAllSecuritySweepTasks@CTCVillage@@AAEXXZ). Ego_r.pdb names the same 5-byte jmp
    // 0x0069D8D1 EndSecuritySweep (strict signature f448c9f6d17c6e3f in both exes) and its target 0x0069D86E InvalidateAndClear...;
    // FableWin.pdb has both (0x02161BAA / 0x021619D9). Declarations only.
    bool IsHeroMurderer();                                   // 0x0065A1FD
#ifdef FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
    void PayFines(long fine);
    void SetFramePlayerLastSeenByGuard(long frame) { FramePlayerLastSeenByGuard=frame; }
    float GetFrameForNextGuardGreeting() const { return (float)FrameForNextGuardGreeting; }
    void SetFrameForNextGuardGreeting(float frame) { FrameForNextGuardGreeting=(long)frame; }
#endif
    void ClearCrimes();                                      // 0x0065C2D0
    void EndSecuritySweep();                                 // 0x006590BF
private:
    void InvalidateAndClearAllSecuritySweepTasks();          // 0x006590A0
public:
#endif
#ifdef FABLE_RETAIL_GUARD_CRIMINAL_UPDATE_PASS29
    CThingAICreature* GetGuardWarningHero() {return GuardWarningHero.Get();}
#ifdef FABLE_RETAIL_CTCVILLAGE_SETGUARDWARNINGHERO_BODY   // 0x00933280; FableWin.pdb tc_village.hpp:246, written in the class
    void SetGuardWarningHero(CThingAICreature* hero) { GuardWarningHero = hero; }
#else
    void SetGuardWarningHero(CThingAICreature*);
#endif
    CCharString GetWarningStringForCurrentCrimes(long,bool&,long&)const;
    void SetHeroAsEnemyBecauseOfCrime(){IsEnemyBecauseOfCrime=true;}
#endif
    bool IsHeroCriminal();                                   // 0x0065BFCE ?IsHeroCriminal@CTCVillage@@QAE_NXZ (Ego_r; chunk 755 row 0x0091EA70)
#ifdef FABLE_RETAIL_CTCVILLAGE_INCREASEHEROENEMYOFGUARDS
    // Retail opt-in (acctC wfA1, row 0x00682810 CTCCreatureOpinionOfHero::InformOfDeed): Ego_r.pdb
    // ?IncreaseHeroEnemyOfGuardsUntil@CTCVillage@@QAEXJ@Z, out of line in retail at 0x006588DC (call 0x00682B90). Declaration only.
    void IncreaseHeroEnemyOfGuardsUntil(long frames);                    // 0x006588DC
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_GUARDFOLLOW
    // Nested opt-in (chunk 755, row 0x0090C540): Ego_r.pdb ?SetGuardFollowingPlayer@CTCVillage@@QAEXPAVCThingAICreature@@@Z (retail
    // 0x0090C780, out of line) and FableWin.pdb ?GetGuardFollowingPlayer@CTCVillage@@QAEPAVCThingAICreature@@XZ (inline in
    // retail: one GetPItem on the packed pointer at +0xBD, 0x0090C5CD). GuardFollowingPlayer stays opaque bytes here.
    void SetGuardFollowingPlayer(CThingAICreature* guard);   // 0x0090C780
    CThingAICreature* GetGuardFollowingPlayer() { return reinterpret_cast<CIntelligentPointer<CThingAICreature>*>(GuardFollowingPlayer)->Get(); }
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_GUARDFOLLOW_TYPED
    // Opt-in (rows 0x0090C670, 0x0090C780): Ego_r.pdb / FableWin.pdb ?SetGuardFollowingPlayer@CTCVillage@@QAEXPAVCThingAICreature@@@Z and
    // FableWin.pdb ?SetNextFrameToFollowPlayer@CTCVillage@@QAEXJ@Z (inline in retail: the store to +0xC8), with GuardFollowingPlayer as the
    // Ego_r.pdb type. Not together with FABLE_RETAIL_CTCVILLAGE_GUARDFOLLOW. Same layout.
    void SetGuardFollowingPlayer(CThingAICreature* guard);   // 0x0090C780
    void SetNextFrameToFollowPlayer(long frame) { NextFrameToFollowPlayer = frame; }
#endif
    FABLE_FORCEINLINE CDefPointer<const CVillageDef> GetPDef() const { return PDef; }   // FableWin ?GetPDef@CTCVillage@@QBE?AV?$CDefPointer@$$CBVCVillageDef@@@@XZ (inline)
#ifdef FABLE_RETAIL_CTCVILLAGE_PEEKVILLAGEPEOPLE
    // Retail opt-in (chunk Q23, row 0x006C1250 CTCBuyableHouse::FrameUpdate, expanding IsHouseBeingUsed): FableWin.pdb
    // ?PeekVillagePeople@CTCVillage@@QBEABV?$list@V?$CIntelligentPointer@VCThingAICreature@@@@...@std@@XZ (inline in Ego_r and retail:
    // the caller reads the list's node word +0x2C in place, 0x006C1443). Its const_iterators are what retail passes to count_if (the
    // const iterator's copy is trivial, so the arguments are plain pushes; the non-const iterator's user copy constructor builds them
    // in their stack slots). No layout change.
    const std::list<CIntelligentPointer<CThingAICreature> >& PeekVillagePeople() const { return VillagePeople; }
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_PEEKVILLAGEBUILDINGS
    // Retail opt-in (B12A run 11, row 0x00502E90 CWorldMap::PopulateRegionWithVillagers): FableWin.pdb
    // ?PeekVillageBuildings@CTCVillage@@QBEABV?$list@V?$CIntelligentPointer@VCThingBuilding@@@@...@std@@XZ (FableWin 0x01C9F6F0; the
    // row's buildings loop takes begin() / end() of it into const_iterators, FableWin +0xB19 / +0xB36). Inline; no layout change.
    const std::list<CIntelligentPointer<CThingBuilding> >& PeekVillageBuildings() const { return VillageBuildings; }
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_BRIBE
    // Retail opt-in (chunk 795, row 0x0092FAB0): Ego_r.pdb ?GetCostToBribe@CTCVillage@@QAEJXZ, out of line in retail (0x006588CF:
    // `mov eax,[ecx+94h] ; mov eax,[eax+0F8h] ; ret`, PDef's CVillageDef::BribeCost; landed as _global::GetMember_dword0x94_deref0xf8).
    long GetCostToBribe();                                               // 0x006588CF
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_LIMBO
    // Retail opt-in (chunk 794, row 0x007039A0 CThingObject::OnHit): FableWin.pdb ?GetVillageLimbo@CTCVillage@@QBE_NXZ, inline in retail
    // (`mov cl,[eax+0B3h]` straight after GetPVillage 0x007EE540). +0xB3 is LaggyLimbo in the retail layout below (Ego_r.pdb +0x13F;
    // Limbo is +0xB2) -- which member the accessor returns is read from the retail byte offset only. Body only: no layout change.
#ifdef FABLE_RETAIL_DEED_FRAME_PASS29
    long GetFramePlayerLastSeenByGuard() const { return FramePlayerLastSeenByGuard; }
#endif
    bool GetVillageLimbo() const { return LaggyLimbo; }
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_PATROLTASK
    // Opt-in (p25M, row 0x0093F3C0 CAIStateGroup_VillageTaskPatrol::Update): Ego_r.pdb / FableWin.pdb
    // ?GetBestPatrolTaskForThing@CTCVillage@@QAEPAVCVillageTaskPatrol@@ABVCThing@@@Z (retail 0x00658E90, out of line: GetBestTaskForThing
    // <CVillageTaskPatrol> 0x0065F856 over PatrolTasks +0x54; GetBestCrateTaskForThing 0x00658EA0 follows it, as in Ego_r) and
    // ?SetPatrolTaskAsAcceptedByThing@CTCVillage@@QAE_NAAVCVillageTaskPatrol@@ABVCThing@@@Z (retail 0x0065852D, the catalog name). Declarations only.
    CVillageTaskPatrol* GetBestPatrolTaskForThing(const CThing& thing);                   // 0x00658E90
    bool SetPatrolTaskAsAcceptedByThing(CVillageTaskPatrol& task, const CThing& thing);  // 0x0065852D
#ifdef FABLE_RETAIL_VILLAGE_PATROL_POSITION_PASS29
    CVillageTaskPatrol* GetFirstUnAssignedPatrolTask();
#endif
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_GETBESTTASKS
    // Opt-in (PLAN6 kit P2_VIL_3, the self rows 0x006590C4..0x006590F4 / 0x00658E90): Ego_r.pdb / FableWin.pdb name the one-call
    // forwarders ?GetBest<Kind>TaskForThing@CTCVillage@@QAEPAV<Task>@@ABVCThing@@@Z, out of line in retail (`lea eax,[ecx+list] ;
    // push eax ; push [esp+8] ; call ; ret 4`), each over its retail 4-byte task list (TorchTasks +0x4C, HornTasks +0x50, CropTasks
    // +0x58, SecuritySweepTasks +0x5C) into the private const member template ??$GetBestTaskForThing@V<Task>@@@CTCVillage@@ABE...
    // (landed 0x00660034 / 0x00660062 / 0x00660090 / 0x006600BE, Patrol 0x0065F856, CarryCrate 0x0065F884). Declarations only.
public:
    CVillageTaskTorch* GetBestTorchTaskForThing(const CThing& thing);                   // 0x006590C4
    CVillageTaskHorn* GetBestHornTaskForThing(const CThing& thing);                     // 0x006590D4
    CVillageTaskPickCrops* GetBestCropTaskForThing(const CThing& thing);                // 0x006590E4
    CVillageTaskSecuritySweep* GetBestSecuritySweepTaskForThing(const CThing& thing);   // 0x006590F4
private:
    template<class T> T* GetBestTaskForThing(const CThing& thing, std::list<CCountedPointer<T> >& tasks) const;
public:
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_CRATEPUTDOWN_DECL
    // P2_VIL_4 opt-in (2026-12-18, row 0x00658EA0 GetBestCrateTaskForThing): add-only, non-virtual, Ego_r.pdb 0x0069ADDA / FableWin.pdb 0x0216B379
    // ?IsThereACratePutDownTask@CTCVillage@@QBE_NXZ (public const), out of line in retail at 0x00658E09 (GetBestCrateTaskForThing calls it
    // first). No other opt-in of this header declares it. Declaration only.
public:
    bool IsThereACratePutDownTask() const;                                // 0x00658E09
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_CRATETASK
    // Chunk 754 (row 0x00943C20 CAIStateGroup_WorkInWarehouse::IsRunnable): Ego_r.pdb / FableWin.pdb
    // ?GetBestCrateTaskForThing@CTCVillage@@QAEPAVCVillageTaskCarryCrate@@ABVCThing@@@Z (retail 0x00658EA0, out of line).
    CVillageTaskCarryCrate* GetBestCrateTaskForThing(const CThing& thing);   // 0x00658EA0
#ifdef FABLE_RETAIL_CTCVILLAGE_WAREHOUSE_UPDATE_PASS27
    // Both PDBs, CTCVillage::SetCrateTaskAsAcceptedByThing and SetCrateTaskAsCompleted.
    bool SetCrateTaskAsAcceptedByThing(CVillageTaskCarryCrate& task, const CThing& thing); // 0x006585BA
    void SetCrateTaskAsCompleted(CIntelligentPointer<CVillageTaskCarryCrate> task);        // 0x0065A053
#endif
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_MIRROREDCRIMES
    // Q19 opt-in (row 0x0065C5BB): Ego_r.pdb ?UpdateMirroredCrimeData@CTCVillage@@QAEXXZ (public). The same opt-in types
    //   PlayersCrimes below as the Ego_r.pdb set<long> (STLport three-word tree; needs FABLE_RETAIL_STLP_SET for begin()/end()).
    void UpdateMirroredCrimeData();                          // 0x0065C5BB
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_FINEAMOUNT
    // Retail opt-in (wf4, row 0x0065A41C): Ego_r.pdb + FableWin.pdb ?GetFineAmountForCurrentCrimes@CTCVillage@@QAEJXZ (public, non-const,
    // out of line at 0x0065A41C; bound by PayFines 0x0065C760, IsHeroCriminal 0x0065BFCE and others). Declaration only: no layout change.
public:
    long GetFineAmountForCurrentCrimes();                    // 0x0065A41C
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_REGIONLEAVINGDURATION
    // Opt-in (pass 33 rows kit g45, row 0x0065A5BB): Ego_r.pdb 0x0069BFC6 + FableWin.pdb 0x02166124
    // ?GetRegionLeavingDurationForCurrentCrimes@CTCVillage@@QAEJXZ (public, non-const). Declaration only: no layout change.
public:
    long GetRegionLeavingDurationForCurrentCrimes();         // 0x0065A5BB
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_TIMELEFTONFINES
    // Opt-in (row 0x0065A28F): Ego_r.pdb and FableWin.pdb ?GetNormalisedTimeLeftOnFines@CTCVillage@@QAEMXZ. Declaration only: no layout change.
public:
    float GetNormalisedTimeLeftOnFines();                    // 0x0065A28F
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_CANAPOLOGISE
    // Opt-in (row 0x0065A686): Ego_r.pdb and FableWin.pdb ?PlayerCanApologiseForCurrentCrimes@CTCVillage@@QAE_NJ@Z. Declaration only: no layout change.
public:
    bool PlayerCanApologiseForCurrentCrimes(long seconds);   // 0x0065A686
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_WITNESSEDCRIME
    // e09 opt-in (row 0x007993F0 CTCShopKeeper::WitnessedCrime): Ego_r.pdb / FableWin.pdb ?HasCrimeBeenReported@CTCVillage@@QAE_NJ@Z
    // (retail 0x0065914B, landed), ?ReportCrime@CTCVillage@@QAEXJ@Z (0x0065CB6B) and ?StartSecuritySweep@CTCVillage@@QAEX_N@Z (0x00659C32,
    // landed), all public and out of line (Ego_d.pdb tc_village.obj records with parameters deed_handle / urgent). Declarations only.
    bool HasCrimeBeenReported(long deed_handle);              // 0x0065914B
    void ReportCrime(long deed_handle);                       // 0x0065CB6B
    void StartSecuritySweep(bool urgent);                     // 0x00659C32
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_CRIMES
    // Retail opt-in (agentNF14, row 0x0065C1FC): Ego_r.pdb ?RemoveCrime@CTCVillage@@QAEXJ@Z (retail 0x0065C146, out of line) and
    // ?RemoveCrimeIfApologisable@CTCVillage@@QAEXJ@Z (0x0065C1FC), both public. Declarations only: no layout change.
    void RemoveCrime(long deedHandle);                       // 0x0065C146
    void RemoveCrimeIfApologisable(long deedHandle);         // 0x0065C1FC
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_APOLOGISE
    // Retail opt-in (agentNF14, rows 0x006585EE / 0x00658604): Ego_r.pdb ?NotifyHasApologised@CTCVillage@@QAEXXZ and
    // ?GetIsHeroEnemyOfGuards@CTCVillage@@QAE_NXZ. The Ego_r donor order NotifyHasApologised, CreateDummyVillagersIfNecessary (an
    // empty body), GetIsHeroEnemyOfGuards is retail's packed run 0x006585EE (stores the world frame to LastFrameApologised +0xd8),
    // the lone `ret` 0x00658603, 0x00658604 (frame < HeroEnemyOfGuardsUntil +0xd4). Declarations only: no layout change.
    void NotifyHasApologised();                              // 0x006585EE
    void CreateDummyVillagersIfNecessary();                  // 0x00658603
    bool GetIsHeroEnemyOfGuards();                           // 0x00658604
#endif
#ifdef FABLE_RETAIL_UPDATE_CURFEW_PASS29
private:
    void UpdateCurfew();
    bool BuildingContainsPlayer(CThingBuilding*);
    bool HomeUsersAreAsleep(CThingBuilding*);
    bool BuildingContainsCorrectVillagers(CThingBuilding*);
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_CURFEW
    // Retail opt-in (chunk Q15 / w24A, row 0x0090C900): Ego_r.pdb ?IsCurfewTime@CTCVillage@@QBE_NXZ (0x00658DB3) and ?IsSociableTime@CTCVillage@@QBE_NXZ (0x00658D5D, landed; the row calls this one -- Q15 had bound IsCurfewTime to it). Declarations only.
public:
    bool IsCurfewTime() const; bool IsSociableTime() const;  // 0x00658DB3 / 0x00658D5D
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_SCHOOLSTORYTIME
    // Opt-in (agentNF26, 2026-11-12, rows 0x00658A35 / 0x00658A80 and their binders): Ego_r.pdb + FableWin.pdb
    // ?IsSchoolTime@CTCVillage@@QBE_NXZ and ?IsStoryTime@CTCVillage@@QBE_NXZ, out of line at 0x00658A35 (IsTimeBetween over
    // CVillageDef::SchoolStartTimes +0x54 / SchoolDuration +0x60) and 0x00658A80 (StoryStartTimes +0x44 / StoryDuration +0x50); Ego_r
    // order IsSchoolTime, IsStoryTime (0x0069A9A4 / 0x0069A9F1) = retail order. IsTimeBetween (0x00658620) is declared here only when
    // FABLE_RETAIL_CTCVILLAGE_ISWORKTIME does not already declare it. Declarations only.
public:
#ifndef FABLE_RETAIL_CTCVILLAGE_ISWORKTIME
    bool IsTimeBetween(const std::vector<long>& start_times, long duration) const;   // 0x00658620
#endif
    bool IsSchoolTime() const;                               // 0x00658A35
    bool IsStoryTime() const;                                // 0x00658A80
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_ISWORKTIME
    // Opt-in (agentNF25b, 2026-11-12, row 0x00658B20 and its binders): Ego_r.pdb + FableWin.pdb ?IsWorkTime@CTCVillage@@QBE_NXZ (out of line at
    // 0x00658B20: IsTimeBetween over CVillageDef::WorkStartTimes +0x64 / WorkDuration +0x70; Ego_r order IsWorkTime, IsCookTime = retail
    // 0x00658B20, 0x00658B6B) and ?IsTimeBetween@CTCVillage@@QBE_NABV?$vector@JV?$allocator@J@std@@@std@@J@Z (0x00658620, landed).
    // Declarations only.
public:
    bool IsTimeBetween(const std::vector<long>& start_times, long duration) const;   // 0x00658620
    bool IsWorkTime() const;                                 // 0x00658B20
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_SETSTANCETOHERO_ONE
public:
    void SetStanceToHero(EVillageStanceToHero stance);       // opt-in (row 0x0065BFBC): both PDBs, 0x0065BFBC. Declaration only.
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_YELLFORHELP
    // Retail opt-in (chunk 2015, row 0x0097FEA0 CAIStateGroupBase::AIAction_FindAGuardAndYellForHelp): Ego_r.pdb
    // ?RemoveApologiseableCrimes@CTCVillage@@QAEXJ@Z (out of line, landed 0x0065CE56) and the FableWin.pdb inline accessors
    // ?IsHeroEnemyBecauseOfCrime@CTCVillage@@QBE_NXZ (`mov cl,[eax+7Ch]`, 0x00980036) and ?SetFrameBribeEnds@CTCVillage@@QAEXJ@Z
    // (`mov dword ptr [eax+0A8h],0`, 0x009803FD). No layout change.
    void RemoveApologiseableCrimes(long deedHandle);         // 0x0065CE56
    bool IsHeroEnemyBecauseOfCrime() const { return IsEnemyBecauseOfCrime; }
    void SetFrameBribeEnds(long frame) { FrameBribeEnds = frame; }
#endif
private:
#ifdef FABLE_RETAIL_CTCVILLAGE_SETENEMYTOHEROSTATUS
    // Opt-in (row 0x0065A852): Ego_r.pdb / FableWin.pdb ?SetEnemyToHeroStatus@CTCVillage@@AAEXXZ. Declaration only.
    void SetEnemyToHeroStatus();                             // 0x0065A852
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_REMOVE_TASK
    // Ego_r/FableWin original private const member template; six retail instances 00660ae2..00660d49.
    template<class T> void RemoveThingFromTask(CIntelligentPointer<CVillageTaskBase> task, const CThing& thing, std::list<CCountedPointer<T> >& task_list) const;
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_UPDATECROWDS
    // Opt-in (row 0x006594BB): Ego_r.pdb / FableWin.pdb ?UpdateCrowds@CTCVillage@@AAEXXZ. Declaration only.
    void UpdateCrowds();                                     // 0x006594BB
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_TASKLIST_MEMBERS
    // Opt-in (rows 0x0065FF5E 0x0065FF8E 0x00660787 0x00660894 0x0066090A 0x00660980 0x006609F6 0x00660A6C): Ego_r.pdb / FableWin.pdb private const
    // member templates. Declarations only.
    template<class T> bool IsThingInTaskList(const CThing& thing, std::list<CCountedPointer<T> >& tasks) const;
    template<class T> bool IsTaskTaken(const CThing& thing, std::list<CCountedPointer<T> >& tasks) const;
    template<class T> void RemoveThingFromTaskList(const CThing& thing, std::list<CCountedPointer<T> >& tasks) const;
#endif
    void CalculateSecuritySweepTasks();                      // 0x00659800 ?CalculateSecuritySweepTasks@CTCVillage@@AAEXXZ
public:
    long             TorchTasksUpdateFrame;                  // +0x0c
    long             FrameStartedSecuritySweep;              // +0x10
    C3DVector        PositionPlayerWasInWhenSecuritySweepCalculated;  // +0x14
    long             LastAweCrowdEventFrame;                 // +0x20
    long             LastLynchCrowdEventFrame;               // +0x24
    std::list<CIntelligentPointer<CThingBuilding> > VillageBuildings; // +0x28
    std::list<CIntelligentPointer<CThingAICreature> > VillagePeople; // +0x2c
    std::list<CIntelligentPointer<CThing> > VillageTorches; // +0x30
    std::list<CIntelligentPointer<CThing> > VillageHorns; // +0x34
    std::list<CIntelligentPointer<CThing> > VillageGates; // +0x38
    std::list<CIntelligentPointer<CThingObject> > VillageCrops; // +0x3c
    std::list<CIntelligentPointer<CThing> > VillageCages; // +0x40
    std::list<CIntelligentPointer<CThing> > VillageCampfires; // +0x44
    std::list<CIntelligentPointer<CThingTrackNode> > VillagePatrols; // +0x48
    std::list<CCountedPointer<CVillageTaskTorch> > TorchTasks; // +0x4c
    std::list<CCountedPointer<CVillageTaskHorn> > HornTasks; // +0x50
    std::list<CCountedPointer<CVillageTaskPatrol> > PatrolTasks; // +0x54
    std::list<CCountedPointer<CVillageTaskPickCrops> > CropTasks; // +0x58
    std::list<CCountedPointer<CVillageTaskSecuritySweep> > SecuritySweepTasks; // +0x5c
    std::list<CCountedPointer<CVillageTaskCarryCrate> > CrateTasks; // +0x60
#ifdef FABLE_RETAIL_VILLAGE_CRATE_TASKS_PASS33
    void AddCrateTasksFromAndTo(const std::vector<long>& from, const std::vector<long>& to);
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_MIRROREDCRIMES
    std::set<long>   PlayersCrimes;                          // +0x64 (Q19 opt-in: the Ego_r.pdb type)
#else
    unsigned char    PlayersCrimes[0xc];                     // +0x64 set<long,std::less<long>,std::allocator<long>_>
#endif
    std::list<CIntelligentPointer<CThingMarker> > VillageMarkers;    // +0x70
    std::list<CIntelligentPointer<CThing> > VillageDummies;          // +0x74
    bool             Initialised;                            // +0x78
    bool             InitiallyPopulated;                     // +0x79
    bool             HasBeenInitiallyPopulated;              // +0x7a
    bool             HornTasksAdded;                         // +0x7b
    bool             IsEnemyBecauseOfCrime;                  // +0x7c
    unsigned char    _pad_0x7d[0x3];                         // +0x7d
    long             FramePlayerLastSeenByGuard;             // +0x80
    bool             InCurfew;                               // +0x84
    unsigned char    _pad_0x85[0x3];                         // +0x85
    long             NumGuards;                              // +0x88
    long             HouseCurrentlyChecking;                 // +0x8c
    bool             TimeIsPaused;                           // +0x90
    unsigned char    _pad_0x91[0x3];                         // +0x91
    CDefPointer<const CVillageDef> PDef;                     // +0x94
#ifdef FABLE_RETAIL_CTCVILLAGE_SETENEMYTOHEROSTATUS
    EVillageStanceToHero StanceToHero;                       // +0x98
#else
    unsigned char    StanceToHero[0x4];                      // +0x98 EVillageStanceToHero
#endif
    long             TimeStopIndex;                          // +0x9c
    long             AmountOfFineAlreadyPaid;                // +0xa0
    long             NextGuardRespawn;                       // +0xa4
    long             FrameBribeEnds;                         // +0xa8
    long             FrameForNextGuardGreeting;              // +0xac
    bool             WorkTimeAccordingToCrier;               // +0xb0
    bool             CurfewTimeAccordingToCrier;             // +0xb1
    bool             Limbo;                                  // +0xb2
    bool             LaggyLimbo;                             // +0xb3
    bool             SecuritySweepUrgent;                    // +0xb4
    unsigned char    _pad_0xb5[0x3];                         // +0xb5
    float            InitialSecuritySweepRadius;             // +0xb8
    bool             TeacherTeaching;                        // +0xbc
#if defined(FABLE_RETAIL_CTCVILLAGE_GUARDFOLLOW_TYPED) || defined(FABLE_RETAIL_CTCVILLAGE_DTOR_CLASS)
    CIntelligentPointer<CThingAICreature> GuardFollowingPlayer;   // +0xbd
    unsigned char    _pad_0xc5[0x3];                         // +0xc5
#else
    unsigned char    GuardFollowingPlayer[0xb];              // +0xbd CIntelligentPointer<CThingAICreature>
#endif
    long             NextFrameToFollowPlayer;                // +0xc8
    bool             LightActiveStateToChange;               // +0xcc
    unsigned char    _pad_0xcd[0x3];                         // +0xcd
    long             MaxFrameToAssignTask;                   // +0xd0
    long             HeroEnemyOfGuardsUntil;                 // +0xd4
    long             LastFrameApologised;                    // +0xd8
#ifdef FABLE_RETAIL_GUARD_CRIMINAL_UPDATE_PASS29
    CIntelligentPointer<CThingAICreature> GuardWarningHero;
#else
    unsigned char    GuardWarningHero[0x8];                  // +0xdc CIntelligentPointer<CThingAICreature>
#endif

    bool             CurrentIsHeroCriminal;                  // +0xe4
    unsigned char    _pad_0xe5[0x3];                         // +0xe5
#ifdef FABLE_RETAIL_CTCVILLAGE_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals the declarations above lack, declaration only (no layout change; the
    // vtable already exists). Slots from the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots;
    // spellings from the Ego_r / FableWin name sets.
public:
    virtual bool HasFrameUpdate() const;  // slot 8, 0x00661245
public:
    virtual bool IsComponentSerialisable() const;  // slot 23, 0x00661248
public:
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_ONSERIALISE_DECL
    // Opt-in (row 0x0065CE9B): the override ?OnSerialise@CTCVillage@@UAEXAAVCPersistContext@@_N@Z, in all three PDBs. Declaration only.
public:
    virtual void OnSerialise(CPersistContext& context, bool full_save);    // 0x0065CE9B
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_VSLOTS3
// agentFAM05 (2026-11-11): retail virtual overrides this declaration lacks, declaration only (no layout change; the vtable exists). Slots from the TLC
// vtable (agentFAM03 proof, re-verified by agentFAM05); spellings from the Ego_r / FableWin name sets. SetVillageLimbo: Ego_r.pdb
// ?SetVillageLimbo@CTCVillage@@QAEX_N@Z, out of line at 0x0065C36E (the landed binding); RemoveVillageMember: Ego_r.pdb / FableWin.pdb / Ego_d
// ?RemoveVillageMember@CTCVillage@@QAEXABVCThing@@@Z, retail 0x0065B6DD (landed; was the non-PDB RemoveThingAndUpdateCameraPoints(CThing*)).
public:
    virtual ETCInterfaceType GetInterfaceType() const;  // slot 21, 0x0066122A
public:
    virtual void OnInitialActivate();  // slot 6, 0x0065CE88
    void SetVillageLimbo(bool limbo);  // 0x0065C36E
    void RemoveVillageMember(const CThing& thing);  // 0x0065B6DD
public:
#endif // FABLE_RETAIL_CTCVILLAGE_VSLOTS3
#ifdef FABLE_RETAIL_CTCVILLAGE_DTOR_CLASS
// Opt-in (row 0x0065B598, the destructor; use with VSLOTS and VSLOTS3): GuardFollowingPlayer above with its Ego_r.pdb type, which the destructor releases, and the
// other five overrides of the class table 0x0125A9AC. Spellings: Ego_r.pdb and FableWin.pdb. Declarations only.
public:
    virtual CCharString GetClassTypeName() const;  // slot 22, 0x0066122E
    virtual void FrameUpdate();  // slot 9, 0x0065C781
    virtual void OnCreate();  // slot 4, 0x00659164
    virtual void OnSerialise(CPersistContext&, bool);  // slot 1, 0x0065CE9B
    virtual void OnKill();  // slot 14, 0x0065B0B4
#endif
};
#ifdef FABLE_RETAIL_CTCVILLAGE_GUARDFOLLOW_SET_BODY
// Nested opt-in (row 0x0090C670 CAIStateGroup_MinionGuardFollowPlayer::OnReplace, where retail expands it): the body of the row 0x0090C780, inline.
inline void CTCVillage::SetGuardFollowingPlayer(CThingAICreature* guard) { GuardFollowingPlayer = guard; }
#endif
#pragma pack(pop)
FABLE_STATIC_ASSERT_AT(286, sizeof(CTCVillage) == 0xe8);
FABLE_STATIC_ASSERT_AT(287, offsetof(CTCVillage, TorchTasksUpdateFrame) == 0xc);
FABLE_STATIC_ASSERT_AT(288, offsetof(CTCVillage, FrameStartedSecuritySweep) == 0x10);
FABLE_STATIC_ASSERT_AT(289, offsetof(CTCVillage, PositionPlayerWasInWhenSecuritySweepCalculated) == 0x14);
FABLE_STATIC_ASSERT_AT(290, offsetof(CTCVillage, LastAweCrowdEventFrame) == 0x20);
FABLE_STATIC_ASSERT_AT(291, offsetof(CTCVillage, LastLynchCrowdEventFrame) == 0x24);
FABLE_STATIC_ASSERT_AT(292, offsetof(CTCVillage, VillageBuildings) == 0x28);
FABLE_STATIC_ASSERT_AT(293, offsetof(CTCVillage, VillagePeople) == 0x2c);
FABLE_STATIC_ASSERT_AT(294, offsetof(CTCVillage, VillageTorches) == 0x30);
FABLE_STATIC_ASSERT_AT(295, offsetof(CTCVillage, VillageHorns) == 0x34);
FABLE_STATIC_ASSERT_AT(296, offsetof(CTCVillage, VillageGates) == 0x38);
FABLE_STATIC_ASSERT_AT(297, offsetof(CTCVillage, VillageCrops) == 0x3c);
FABLE_STATIC_ASSERT_AT(298, offsetof(CTCVillage, VillageCages) == 0x40);
FABLE_STATIC_ASSERT_AT(299, offsetof(CTCVillage, VillageCampfires) == 0x44);
FABLE_STATIC_ASSERT_AT(300, offsetof(CTCVillage, VillagePatrols) == 0x48);
FABLE_STATIC_ASSERT_AT(301, offsetof(CTCVillage, TorchTasks) == 0x4c);
FABLE_STATIC_ASSERT_AT(302, offsetof(CTCVillage, HornTasks) == 0x50);
FABLE_STATIC_ASSERT_AT(303, offsetof(CTCVillage, PatrolTasks) == 0x54);
FABLE_STATIC_ASSERT_AT(304, offsetof(CTCVillage, CropTasks) == 0x58);
FABLE_STATIC_ASSERT_AT(305, offsetof(CTCVillage, SecuritySweepTasks) == 0x5c);
FABLE_STATIC_ASSERT_AT(306, offsetof(CTCVillage, CrateTasks) == 0x60);
FABLE_STATIC_ASSERT_AT(307, offsetof(CTCVillage, PlayersCrimes) == 0x64);
FABLE_STATIC_ASSERT_AT(308, offsetof(CTCVillage, VillageMarkers) == 0x70);
FABLE_STATIC_ASSERT_AT(309, offsetof(CTCVillage, VillageDummies) == 0x74);
FABLE_STATIC_ASSERT_AT(310, offsetof(CTCVillage, Initialised) == 0x78);
FABLE_STATIC_ASSERT_AT(311, offsetof(CTCVillage, InitiallyPopulated) == 0x79);
FABLE_STATIC_ASSERT_AT(312, offsetof(CTCVillage, HasBeenInitiallyPopulated) == 0x7a);
FABLE_STATIC_ASSERT_AT(313, offsetof(CTCVillage, HornTasksAdded) == 0x7b);
FABLE_STATIC_ASSERT_AT(314, offsetof(CTCVillage, IsEnemyBecauseOfCrime) == 0x7c);
FABLE_STATIC_ASSERT_AT(315, offsetof(CTCVillage, FramePlayerLastSeenByGuard) == 0x80);
FABLE_STATIC_ASSERT_AT(316, offsetof(CTCVillage, InCurfew) == 0x84);
FABLE_STATIC_ASSERT_AT(317, offsetof(CTCVillage, NumGuards) == 0x88);
FABLE_STATIC_ASSERT_AT(318, offsetof(CTCVillage, HouseCurrentlyChecking) == 0x8c);
FABLE_STATIC_ASSERT_AT(319, offsetof(CTCVillage, TimeIsPaused) == 0x90);
FABLE_STATIC_ASSERT_AT(320, offsetof(CTCVillage, PDef) == 0x94);
FABLE_STATIC_ASSERT_AT(321, offsetof(CTCVillage, StanceToHero) == 0x98);
FABLE_STATIC_ASSERT_AT(322, offsetof(CTCVillage, TimeStopIndex) == 0x9c);
FABLE_STATIC_ASSERT_AT(323, offsetof(CTCVillage, AmountOfFineAlreadyPaid) == 0xa0);
FABLE_STATIC_ASSERT_AT(324, offsetof(CTCVillage, NextGuardRespawn) == 0xa4);
FABLE_STATIC_ASSERT_AT(325, offsetof(CTCVillage, FrameBribeEnds) == 0xa8);
FABLE_STATIC_ASSERT_AT(326, offsetof(CTCVillage, FrameForNextGuardGreeting) == 0xac);
FABLE_STATIC_ASSERT_AT(327, offsetof(CTCVillage, WorkTimeAccordingToCrier) == 0xb0);
FABLE_STATIC_ASSERT_AT(328, offsetof(CTCVillage, CurfewTimeAccordingToCrier) == 0xb1);
FABLE_STATIC_ASSERT_AT(329, offsetof(CTCVillage, Limbo) == 0xb2);
FABLE_STATIC_ASSERT_AT(330, offsetof(CTCVillage, LaggyLimbo) == 0xb3);
FABLE_STATIC_ASSERT_AT(331, offsetof(CTCVillage, SecuritySweepUrgent) == 0xb4);
FABLE_STATIC_ASSERT_AT(332, offsetof(CTCVillage, InitialSecuritySweepRadius) == 0xb8);
FABLE_STATIC_ASSERT_AT(333, offsetof(CTCVillage, TeacherTeaching) == 0xbc);
FABLE_STATIC_ASSERT_AT(334, offsetof(CTCVillage, GuardFollowingPlayer) == 0xbd);
FABLE_STATIC_ASSERT_AT(335, offsetof(CTCVillage, NextFrameToFollowPlayer) == 0xc8);
FABLE_STATIC_ASSERT_AT(336, offsetof(CTCVillage, LightActiveStateToChange) == 0xcc);
FABLE_STATIC_ASSERT_AT(337, offsetof(CTCVillage, MaxFrameToAssignTask) == 0xd0);
FABLE_STATIC_ASSERT_AT(338, offsetof(CTCVillage, HeroEnemyOfGuardsUntil) == 0xd4);
FABLE_STATIC_ASSERT_AT(339, offsetof(CTCVillage, LastFrameApologised) == 0xd8);
FABLE_STATIC_ASSERT_AT(340, offsetof(CTCVillage, GuardWarningHero) == 0xdc);
FABLE_STATIC_ASSERT_AT(341, offsetof(CTCVillage, CurrentIsHeroCriminal) == 0xe4);
#else // flattened Ego_r layout (the landed default)

// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CTCVillage = 0x174.
// Container layout: retail STLport 4.6 (list 4, vector/map/set/string/CArray 0xc, deque 0x28, CVectorMap 0x10, bases from Fable.exe RTTI): sizeof CTCVillage = 0xe8.
// Retail evidence: 1 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

class CDefPointeeBase;

#pragma pack(push, 1)
class CTCVillage {
public:
#ifdef FABLE_RETAIL_CTCVILLAGE_FLAT_SETSTANCETOHERO_ONE
    // Opt-in (row 0x0089FE20) for the flattened view: both PDBs. Declaration only.
    void SetStanceToHero(enum EVillageStanceToHero stance);              // 0x0065BFBC
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_SCHOOLSTORYTIME
    // Opt-in (agentNF26, 2026-11-12) for the flattened view, same declarations as the retail branch's block: Ego_r.pdb + FableWin.pdb
    // ?IsSchoolTime@CTCVillage@@QBE_NXZ (0x00658A35) and ?IsStoryTime@CTCVillage@@QBE_NXZ (0x00658A80). Declarations only; no layout change.
    bool IsSchoolTime() const;                               // 0x00658A35
    bool IsStoryTime() const;                                // 0x00658A80
#endif
    void*            __vftable;                              // +0x00 vptr, or first dword of a flattened base subobject
    unsigned char    _pad_0x04[0x4];                         // +0x04
    unsigned char    _pad_0x08[0x4];                         // +0x08
    long             TorchTasksUpdateFrame;                  // +0x0c
    long             FrameStartedSecuritySweep;              // +0x10
    float            PositionPlayerWasInWhenSecuritySweepCalculated_X; // +0x14 C3DVector::X
    float            PositionPlayerWasInWhenSecuritySweepCalculated_Y; // +0x18 C3DVector::Y
    float            PositionPlayerWasInWhenSecuritySweepCalculated_Z; // +0x1c C3DVector::Z
    long             LastAweCrowdEventFrame;                 // +0x20
    long             LastLynchCrowdEventFrame;               // +0x24
    unsigned char    VillageBuildings[0x4];                  // +0x28 list<CIntelligentPointer<CThingBuilding>,std::allocator<CIntelligentPointer<CThingBuilding>_>_>
    unsigned char    VillagePeople[0x4];                     // +0x2c list<CIntelligentPointer<CThingAICreature>,std::allocator<CIntelligentPointer<CThingAICreature>_>_>
    unsigned char    VillageTorches[0x4];                    // +0x30 list<CIntelligentPointer<CThing>,std::allocator<CIntelligentPointer<CThing>_>_>
    unsigned char    VillageHorns[0x4];                      // +0x34 list<CIntelligentPointer<CThing>,std::allocator<CIntelligentPointer<CThing>_>_>
    unsigned char    VillageGates[0x4];                      // +0x38 list<CIntelligentPointer<CThing>,std::allocator<CIntelligentPointer<CThing>_>_>
    unsigned char    VillageCrops[0x4];                      // +0x3c list<CIntelligentPointer<CThingObject>,std::allocator<CIntelligentPointer<CThingObject>_>_>
    unsigned char    VillageCages[0x4];                      // +0x40 list<CIntelligentPointer<CThing>,std::allocator<CIntelligentPointer<CThing>_>_>
    unsigned char    VillageCampfires[0x4];                  // +0x44 list<CIntelligentPointer<CThing>,std::allocator<CIntelligentPointer<CThing>_>_>
    unsigned char    VillagePatrols[0x4];                    // +0x48 list<CIntelligentPointer<CThingTrackNode>,std::allocator<CIntelligentPointer<CThingTrackNode>_>_>
    unsigned char    TorchTasks[0x4];                        // +0x4c list<CCountedPointer<CVillageTaskTorch>,std::allocator<CCountedPointer<CVillageTaskTorch>_>_>
    unsigned char    HornTasks[0x4];                         // +0x50 list<CCountedPointer<CVillageTaskHorn>,std::allocator<CCountedPointer<CVillageTaskHorn>_>_>
    unsigned char    PatrolTasks[0x4];                       // +0x54 list<CCountedPointer<CVillageTaskPatrol>,std::allocator<CCountedPointer<CVillageTaskPatrol>_>_>
    unsigned char    CropTasks[0x4];                         // +0x58 list<CCountedPointer<CVillageTaskPickCrops>,std::allocator<CCountedPointer<CVillageTaskPickCrops>_>_>
    unsigned char    SecuritySweepTasks[0x4];                // +0x5c list<CCountedPointer<CVillageTaskSecuritySweep>,std::allocator<CCountedPointer<CVillageTaskSecuritySweep>_>_>
    unsigned char    CrateTasks[0x4];                        // +0x60 list<CCountedPointer<CVillageTaskCarryCrate>,std::allocator<CCountedPointer<CVillageTaskCarryCrate>_>_>
    unsigned char    PlayersCrimes[0xc];                     // +0x64 set<long,std::less<long>,std::allocator<long>_>
    unsigned char    VillageMarkers[0x4];                    // +0x70 list<CIntelligentPointer<CThingMarker>,std::allocator<CIntelligentPointer<CThingMarker>_>_>
    unsigned char    VillageDummies[0x4];                    // +0x74 list<CIntelligentPointer<CThing>,std::allocator<CIntelligentPointer<CThing>_>_>
    bool             Initialised;                            // +0x78
    bool             InitiallyPopulated;                     // +0x79
    bool             HasBeenInitiallyPopulated;              // +0x7a
    bool             HornTasksAdded;                         // +0x7b
    bool             IsEnemyBecauseOfCrime;                  // +0x7c
    unsigned char    _pad_0x7d[0x3];                         // +0x7d
    long             FramePlayerLastSeenByGuard;             // +0x80
    bool             InCurfew;                               // +0x84
    unsigned char    _pad_0x85[0x3];                         // +0x85
    long             NumGuards;                              // +0x88
    long             HouseCurrentlyChecking;                 // +0x8c
    bool             TimeIsPaused;                           // +0x90
    unsigned char    _pad_0x91[0x3];                         // +0x91
    CDefPointeeBase* PDef_Object;                            // +0x94 CDefPointer<CVillageDef_const_>::Object
    unsigned char    StanceToHero[0x4];                      // +0x98 EVillageStanceToHero
    long             TimeStopIndex;                          // +0x9c
    long             AmountOfFineAlreadyPaid;                // +0xa0
    long             NextGuardRespawn;                       // +0xa4
    long             FrameBribeEnds;                         // +0xa8
    long             FrameForNextGuardGreeting;              // +0xac
    bool             WorkTimeAccordingToCrier;               // +0xb0
    bool             CurfewTimeAccordingToCrier;             // +0xb1
    bool             Limbo;                                  // +0xb2
    bool             LaggyLimbo;                             // +0xb3
    bool             SecuritySweepUrgent;                    // +0xb4
    unsigned char    _pad_0xb5[0x3];                         // +0xb5
    float            InitialSecuritySweepRadius;             // +0xb8
    bool             TeacherTeaching;                        // +0xbc
    unsigned char    GuardFollowingPlayer[0xb];              // +0xbd CIntelligentPointer<CThingAICreature>
    long             NextFrameToFollowPlayer;                // +0xc8
    bool             LightActiveStateToChange;               // +0xcc
    unsigned char    _pad_0xcd[0x3];                         // +0xcd
    long             MaxFrameToAssignTask;                   // +0xd0
    long             HeroEnemyOfGuardsUntil;                 // +0xd4
    long             LastFrameApologised;                    // +0xd8
    unsigned char    GuardWarningHero[0x8];                  // +0xdc CIntelligentPointer<CThingAICreature>
    bool             CurrentIsHeroCriminal;                  // +0xe4
    unsigned char    _pad_0xe5[0x3];                         // +0xe5
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(433, sizeof(CTCVillage) == 0xe8);
FABLE_STATIC_ASSERT_AT(434, offsetof(CTCVillage, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(435, offsetof(CTCVillage, TorchTasksUpdateFrame) == 0xc);
FABLE_STATIC_ASSERT_AT(436, offsetof(CTCVillage, FrameStartedSecuritySweep) == 0x10);
FABLE_STATIC_ASSERT_AT(437, offsetof(CTCVillage, PositionPlayerWasInWhenSecuritySweepCalculated_X) == 0x14);
FABLE_STATIC_ASSERT_AT(438, offsetof(CTCVillage, PositionPlayerWasInWhenSecuritySweepCalculated_Y) == 0x18);
FABLE_STATIC_ASSERT_AT(439, offsetof(CTCVillage, PositionPlayerWasInWhenSecuritySweepCalculated_Z) == 0x1c);
FABLE_STATIC_ASSERT_AT(440, offsetof(CTCVillage, LastAweCrowdEventFrame) == 0x20);
FABLE_STATIC_ASSERT_AT(441, offsetof(CTCVillage, LastLynchCrowdEventFrame) == 0x24);
FABLE_STATIC_ASSERT_AT(442, offsetof(CTCVillage, VillageBuildings) == 0x28);
FABLE_STATIC_ASSERT_AT(443, offsetof(CTCVillage, VillagePeople) == 0x2c);
FABLE_STATIC_ASSERT_AT(444, offsetof(CTCVillage, VillageTorches) == 0x30);
FABLE_STATIC_ASSERT_AT(445, offsetof(CTCVillage, VillageHorns) == 0x34);
FABLE_STATIC_ASSERT_AT(446, offsetof(CTCVillage, VillageGates) == 0x38);
FABLE_STATIC_ASSERT_AT(447, offsetof(CTCVillage, VillageCrops) == 0x3c);
FABLE_STATIC_ASSERT_AT(448, offsetof(CTCVillage, VillageCages) == 0x40);
FABLE_STATIC_ASSERT_AT(449, offsetof(CTCVillage, VillageCampfires) == 0x44);
FABLE_STATIC_ASSERT_AT(450, offsetof(CTCVillage, VillagePatrols) == 0x48);
FABLE_STATIC_ASSERT_AT(451, offsetof(CTCVillage, TorchTasks) == 0x4c);
FABLE_STATIC_ASSERT_AT(452, offsetof(CTCVillage, HornTasks) == 0x50);
FABLE_STATIC_ASSERT_AT(453, offsetof(CTCVillage, PatrolTasks) == 0x54);
FABLE_STATIC_ASSERT_AT(454, offsetof(CTCVillage, CropTasks) == 0x58);
FABLE_STATIC_ASSERT_AT(455, offsetof(CTCVillage, SecuritySweepTasks) == 0x5c);
FABLE_STATIC_ASSERT_AT(456, offsetof(CTCVillage, CrateTasks) == 0x60);
FABLE_STATIC_ASSERT_AT(457, offsetof(CTCVillage, PlayersCrimes) == 0x64);
FABLE_STATIC_ASSERT_AT(458, offsetof(CTCVillage, VillageMarkers) == 0x70);
FABLE_STATIC_ASSERT_AT(459, offsetof(CTCVillage, VillageDummies) == 0x74);
FABLE_STATIC_ASSERT_AT(460, offsetof(CTCVillage, Initialised) == 0x78);
FABLE_STATIC_ASSERT_AT(461, offsetof(CTCVillage, InitiallyPopulated) == 0x79);
FABLE_STATIC_ASSERT_AT(462, offsetof(CTCVillage, HasBeenInitiallyPopulated) == 0x7a);
FABLE_STATIC_ASSERT_AT(463, offsetof(CTCVillage, HornTasksAdded) == 0x7b);
FABLE_STATIC_ASSERT_AT(464, offsetof(CTCVillage, IsEnemyBecauseOfCrime) == 0x7c);
FABLE_STATIC_ASSERT_AT(465, offsetof(CTCVillage, FramePlayerLastSeenByGuard) == 0x80);
FABLE_STATIC_ASSERT_AT(466, offsetof(CTCVillage, InCurfew) == 0x84);
FABLE_STATIC_ASSERT_AT(467, offsetof(CTCVillage, NumGuards) == 0x88);
FABLE_STATIC_ASSERT_AT(468, offsetof(CTCVillage, HouseCurrentlyChecking) == 0x8c);
FABLE_STATIC_ASSERT_AT(469, offsetof(CTCVillage, TimeIsPaused) == 0x90);
FABLE_STATIC_ASSERT_AT(470, offsetof(CTCVillage, PDef_Object) == 0x94);
FABLE_STATIC_ASSERT_AT(471, offsetof(CTCVillage, StanceToHero) == 0x98);
FABLE_STATIC_ASSERT_AT(472, offsetof(CTCVillage, TimeStopIndex) == 0x9c);
FABLE_STATIC_ASSERT_AT(473, offsetof(CTCVillage, AmountOfFineAlreadyPaid) == 0xa0);
FABLE_STATIC_ASSERT_AT(474, offsetof(CTCVillage, NextGuardRespawn) == 0xa4);
FABLE_STATIC_ASSERT_AT(475, offsetof(CTCVillage, FrameBribeEnds) == 0xa8);
FABLE_STATIC_ASSERT_AT(476, offsetof(CTCVillage, FrameForNextGuardGreeting) == 0xac);
FABLE_STATIC_ASSERT_AT(477, offsetof(CTCVillage, WorkTimeAccordingToCrier) == 0xb0);
FABLE_STATIC_ASSERT_AT(478, offsetof(CTCVillage, CurfewTimeAccordingToCrier) == 0xb1);
FABLE_STATIC_ASSERT_AT(479, offsetof(CTCVillage, Limbo) == 0xb2);
FABLE_STATIC_ASSERT_AT(480, offsetof(CTCVillage, LaggyLimbo) == 0xb3);
FABLE_STATIC_ASSERT_AT(481, offsetof(CTCVillage, SecuritySweepUrgent) == 0xb4);
FABLE_STATIC_ASSERT_AT(482, offsetof(CTCVillage, InitialSecuritySweepRadius) == 0xb8);
FABLE_STATIC_ASSERT_AT(483, offsetof(CTCVillage, TeacherTeaching) == 0xbc);
FABLE_STATIC_ASSERT_AT(484, offsetof(CTCVillage, GuardFollowingPlayer) == 0xbd);
FABLE_STATIC_ASSERT_AT(485, offsetof(CTCVillage, NextFrameToFollowPlayer) == 0xc8);
FABLE_STATIC_ASSERT_AT(486, offsetof(CTCVillage, LightActiveStateToChange) == 0xcc);
FABLE_STATIC_ASSERT_AT(487, offsetof(CTCVillage, MaxFrameToAssignTask) == 0xd0);
FABLE_STATIC_ASSERT_AT(488, offsetof(CTCVillage, HeroEnemyOfGuardsUntil) == 0xd4);
FABLE_STATIC_ASSERT_AT(489, offsetof(CTCVillage, LastFrameApologised) == 0xd8);
FABLE_STATIC_ASSERT_AT(490, offsetof(CTCVillage, GuardWarningHero) == 0xdc);
FABLE_STATIC_ASSERT_AT(491, offsetof(CTCVillage, CurrentIsHeroCriminal) == 0xe4);

#endif // FABLE_RETAIL_CTCVILLAGE

#ifdef FABLE_RETAIL_CTCVILLAGE_REMOVE_TASK_BODY
// Nested opt-in (needs _REMOVE_TASK, FABLE_RETAIL_STLP_LIST and FABLE_RETAIL_STLP_FIND_IF_INPUT): the body of the member template, for the rows of the
// six task lists.
#include "engine/CIsTask.h"
#include "stlport/fable_algorithm.h"
template<class T> void CTCVillage::RemoveThingFromTask(CIntelligentPointer<CVillageTaskBase> task, const CThing& thing, std::list<CCountedPointer<T> >& task_list) const
{
    if (task->IsThingInvolvedWithTask(thing)) {
        bool remove_task;
        task->RemoveThingFromTask(thing, remove_task);
        if (remove_task) {
            typename std::list<CCountedPointer<T> >::iterator task_it = std::find_if(task_list.begin(), task_list.end(), CIsTask(*task.Get()));
            task_list.erase(task_it);
        }
    }
}
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_REMOVETHINGFROMTASKLIST_BODY
// Nested opt-in (needs _TASKLIST_MEMBERS and FABLE_RETAIL_STLP_LIST): the body of the member template, for the rows of the six task lists. The
// converted task is a named object of its own block and the loop steps with a second iterator, as the frame of 0x00660787 shows.
#include "engine/CVillageTaskBase.h"
template<class T> void CTCVillage::RemoveThingFromTaskList(const CThing& thing, std::list<CCountedPointer<T> >& tasks) const
{
    typename std::list<CCountedPointer<T> >::iterator it = tasks.begin();
    typename std::list<CCountedPointer<T> >::iterator end = tasks.end();
    typename std::list<CCountedPointer<T> >::iterator next = it;
    while (it != end) {
        ++next;
        bool involved;
        {
            CCountedPointer<CVillageTaskBase> task(*it);
            involved = task->IsThingInvolvedWithTask(thing);
        }
        if (involved) {
            bool remove_task;
            (*it)->RemoveThingFromTask(thing, remove_task);
            if (remove_task) tasks.erase(it);
        }
        it = next;
    }
}
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_CLEAROUTINVALIDTASKS_BODY
// Nested opt-in (kit E4_CALLS_1, rows 0x0066106D 0x0066107F 0x00661091 0x006610A3 0x006610B5): the body of the member template and the
// predicate of its remove_if (CIsNotValid<T>, Ego_r.pdb). The empty predicate is passed by value: VC7.1 pushes the word of the dead
// argument slot. It is a named object: a temporary `CIsNotValid<T>()` would be zeroed first.
template<class T> class CIsNotValid { public: bool operator()(const CCountedPointer<T>& task) const; };
template<class T> void CTCVillage::ClearOutInvalidTasks(std::list<CCountedPointer<T> >& tasks) const
{
    CIsNotValid<T> is_not_valid;
    tasks.remove_if(is_not_valid);
}
#endif
#endif // FABLE_ENGINE_CTCVILLAGE_H
