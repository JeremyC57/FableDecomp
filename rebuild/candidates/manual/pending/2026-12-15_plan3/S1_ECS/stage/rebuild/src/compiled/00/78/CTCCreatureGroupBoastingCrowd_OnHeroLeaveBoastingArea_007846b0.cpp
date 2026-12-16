// CTCCreatureGroupBoastingCrowd::OnHeroLeaveBoastingArea() -- the hero left the boasting area: after a boast the crowd
// goes to well/ill wishes (7/8), otherwise to "annoyed, no boasting" (9) while the quest manager still has boasts, or
// dies (0); the remaining opinion sources clear after 30..60 seconds
// Leaf: ?OnHeroLeaveBoastingArea@CTCCreatureGroupBoastingCrowd@@QAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). By-value members re-padded to the header layout (re-padded by-value maps +8).
// Naming wave 18: the global stand-in g_framesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Naming wave 18: the global stand-in g_pQuestManager (0x013B89FC) is the private static CCountedPointer<CQuestManager>
//   CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
//
// Retail 0x007846B0, 624 bytes (plain `ret`); EnterCrowdState (0x00784260) is defined in this TU and retail inlines the
// constant-9 call.
// Unit (N3 S1_ECS, Option S): this file is the one translation unit of 0x00784260 (EnterCrowdState, its thin row includes this file) and
//   0x007846B0. Ego_r and FableWin both list the two procs in tc_creature_group_boasting_crowd.obj (Ego_r procs 4 and 8, FableWin 18 and
//   13), and retail inlines the state-9 call here, so the body has to be in this unit (EXTRA_RULES: an out-of-line member that a
//   same-object row defines strongly because retail inlines it there is settled by unit membership). Until this kit this file defined a
//   second strong copy under the old spelling ?EnterCrowdState@CTCCreatureGroupBoastingCrowd@@QAEXJ@Z (masked-equal to retail
//   0x00784260) beside the 0x00784260 row's own, and bound 0x00700780 as a made-up ?AddOpinionSource@COpinionReactionManager@@...;
//   one definition survives, this one, with the PDB names below (the 0x00784260 row's model).
//   EnterCrowdState @ 0x00784260 callees: CTCBase::GetWorld @ 0x00686A70, CBaseIntelligentPointer::GetPItem @ 0x00A01B50,
//   COpinionReactionManager::ClearOpinionSource @ 0x007008C0 / AttachOpinionSource @ 0x00700780, CVectorMap::LowerBound @ 0x0040F020,
//   CTCHeroOpinionDeedLog::RemoveDeedStillSearchingForWitnesses @ 0x006C5920 / PostDeed @ 0x006C6990, the CCharString members, CThing::Kill
//   @ 0x004C9B80, CThing::GetPos @ 0x004C73D0 (614 bytes, `ret 4`, jump table at 0x007844C8).
#include "engine/C3DVector.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
class CTCBase;

#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CTCOpinionSource;
class COpinionReactionManager { public:
    void ClearOpinionSource(CThing& source, bool immediately);   // 0x007008C0
    bool AttachOpinionSource(CThing& source, const CCharString& name, CTCOpinionSource** ppSource) const;   // 0x00700780 (Ego_r + FableWin; the out pointer is left uninitialised: retail homes it in the dead lookup-key slot)
};
class CWorld { public:
    unsigned char _pad00[0x74];
    COpinionReactionManager* POpinionReactionManager;        // +0x74
    static long __fastcall GetFrame();   // 0x0049D870 ?GetFrame@CWorld@@SIJXZ
};
#include "engine/EOpinionDeedType.h"
enum EOpinionPostDeedType { };                   // Ego_r.pdb enum (values used here by number)
class CFaction;
class CThingAICreature;
class CTCHeroOpinionDeedLog { public:
    // 0x006C5920 (naming kit n04): Ego_r.pdb + FableWin.pdb ?RemoveDeedStillSearchingForWitnesses@CTCHeroOpinionDeedLog@@QAEXJ@Z, the landed self
    // there. Body: stamps the deed's frame, clears its +0x21 flag and unlinks the handle from OpinionDeedsSearchingForWitnesses; the full
    // RemoveDeed (map erase + delete) is 0x006C59E0. Retail order = FableWin's: StillSearching, Decriminalise 0x006C59A0, RemoveDeed.
    void RemoveDeedStillSearchingForWitnesses(long handle);   // 0x006C5920
    long PostDeed(EOpinionDeedType type, const C3DVector& position, const CThing* thing, CThingAICreature* creature,
                  EOpinionPostDeedType postType, bool b1, bool b2, const CFaction* faction, bool b3, long l1);   // 0x006C6990 Ego_r.pdb / FableWin.pdb (engine/CTCHeroOpinionDeedLog.h)
};
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"

#include "engine/CCountedPointer.h"
template <class T> class CTBaseSingletonNoDefaultAlloc {              // the CRTP singleton base of CQuestManager
    static CCountedPointer<T> PClass;                                // 0x013B89FC ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@0V?$CCountedPointer@VCQuestManager@@@@A (private static)
public:
    static T& __fastcall Get() { return *PClass; }                   // Ego_r / FableWin ?Get@?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@SIAAVCQuestManager@@XZ (inline)
};
class CQuestManager { public:
    unsigned char _pad00[0x68];
    struct SNode { SNode* next; SNode* prev; };
    SNode* BoastsNode;                                       // +0x68 (list head node)
    bool BoastsEmpty() const { return BoastsNode->next == BoastsNode; }
};
class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};
float __fastcall GFFloatRandom(float range, unsigned long* seed);   // 0x004978A0
class CTCBase
{
public:
    virtual void v00();
protected:
    unsigned long* GetPWorldSeed() const;   // 0x00686DA0
    CWorld& GetWorld() const;   // 0x00686A70
};
class CTCCreatureGroup : public CTCBase
{
public:
};

class CTCCreatureGroupBoastingCrowd : public CTCCreatureGroup { public:
    CThing* ParentThing;                                     // +0x04 (CTCBase)
    unsigned char _pad08[0x24 - 0x08];
    CIntelligentPointer<CThing> PHero;                           // +0x24
    long CrowdState;                                         // +0x2c
    long CurrentEncouragementState;                          // +0x30
    bool HeroBoasted;                                        // +0x34
    bool HeroMadeGoodBoast;                                  // +0x35
    long CurrentOpinionDeedHandle;                           // +0x38
    long HeroOpinionSourcesPushed;                           // +0x3c
    long FrameToClearRemainingOpinionSources;                // +0x40
    long FrameToLeavePostBoastState;                         // +0x44
    enum EBoastingCrowdState { EBCS_FORCE_LONG = 0x7fffffff };   // nested (both PDBs: W4EBoastingCrowdState@1@); the states stay the landed numbers
private:
    // Ego_r + FableWin ?EnterCrowdState@CTCCreatureGroupBoastingCrowd@@AAEXW4EBoastingCrowdState@1@@Z (private, nested enum); 0x00784260
    void EnterCrowdState(EBoastingCrowdState state);
public:
    void OnHeroLeaveBoastingArea();
};

// CTCCreatureGroupBoastingCrowd::EnterCrowdState(EBoastingCrowdState state) @ 0x00784260 (graded by its thin row): leave the current crowd
// state (pop one pushed hero opinion source, remove the pending opinion deed from the hero's log) and enter the new one: push its opinion
// source on the hero and log its opinion deed (state 0 kills the crowd thing); nothing happens when already in the state or in state 10.
void CTCCreatureGroupBoastingCrowd::EnterCrowdState(EBoastingCrowdState state)
{
    if (CrowdState == state || CrowdState == 10)
        return;
    if (HeroOpinionSourcesPushed > 0) {
        COpinionReactionManager* manager = GetWorld().POpinionReactionManager;
        manager->ClearOpinionSource(*PHero.Get(), true);
        --HeroOpinionSourcesPushed;
    }
    if (CurrentOpinionDeedHandle != -1) {
        CTCHeroOpinionDeedLog* log;
        if (PHero.Get() && !PHero.Get()->IsDead() && PHero.Get()->GetTC(TCI_HERO_OPINION_DEED_LOG, &log))
            log->RemoveDeedStillSearchingForWitnesses(CurrentOpinionDeedHandle);
        CurrentOpinionDeedHandle = -1;
    }
    CCharString sourceName("");
    long deedType = 0;
    switch (state) {
    case 0:
        ParentThing->Kill(true);
        break;
    case 1:
        sourceName = "OPINION_SOURCE_HERO_BOASTING_ANTICIPATION";
        deedType = 0x40;
        break;
    case 2:
        sourceName = "OPINION_SOURCE_HERO_BOASTING_ENCOURAGEMENT";
        deedType = 0x41;
        break;
    case 3:
        sourceName = "OPINION_SOURCE_HERO_BOASTING_ENCOURAGEMENT";
        deedType = 0x42;
        break;
    case 4:
        sourceName = "OPINION_SOURCE_HERO_BOASTING_ENCOURAGEMENT";
        deedType = 0x43;
        break;
    case 5:
        sourceName = "OPINION_SOURCE_HERO_BOASTING_POST_BOAST_GOOD";
        break;
    case 6:
        sourceName = "OPINION_SOURCE_HERO_BOASTING_POST_BOAST_EVIL";
        break;
    case 7:
        sourceName = "OPINION_SOURCE_HERO_BOASTING_WELL_WISHES";
        deedType = 0x44;
        break;
    case 8:
        sourceName = "OPINION_SOURCE_HERO_BOASTING_ILL_WISHES";
        break;
    case 9:
        sourceName = "OPINION_SOURCE_HERO_BOASTING_ANNOYED_NO_BOASTING";
        deedType = 0x45;
        break;
    case 10:
        sourceName = "OPINION_SOURCE_HERO_BOASTING_HERO_ATTACKED_CROWD";
        break;
    }
    if (sourceName != "") {
        COpinionReactionManager* manager = GetWorld().POpinionReactionManager;
        CTCOpinionSource* attached;
        if (manager->AttachOpinionSource(*PHero.Get(), sourceName, &attached))
            ++HeroOpinionSourcesPushed;
    }
    if (deedType) {
        CTCHeroOpinionDeedLog* log;
        if (PHero.Get() && !PHero.Get()->IsDead() && PHero.Get()->GetTC(TCI_HERO_OPINION_DEED_LOG, &log))
            CurrentOpinionDeedHandle = log->PostDeed((EOpinionDeedType)deedType, PHero.Get()->GetPos(), 0, 0, (EOpinionPostDeedType)2, false, true, 0, false, 0);
    }
    CrowdState = state;
}

void CTCCreatureGroupBoastingCrowd::OnHeroLeaveBoastingArea()
{
    if (HeroBoasted) {
        long fps = CMainGameComponent::GetConstantFPS();
        float delay = (GFFloatRandom(0.5f, GetPWorldSeed()) + 0.5f) * fps * 60.0f;
        FrameToClearRemainingOpinionSources = (long)(CWorld::GetFrame() + delay);
        EnterCrowdState((EBoastingCrowdState)(HeroMadeGoodBoast ? 7 : 8));
        return;
    }
    if (!CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get().BoastsEmpty()) {
        long fps = CMainGameComponent::GetConstantFPS();
        float delay = (GFFloatRandom(0.5f, GetPWorldSeed()) + 0.5f) * fps * 60.0f;
        FrameToClearRemainingOpinionSources = (long)(CWorld::GetFrame() + delay);
        EnterCrowdState((EBoastingCrowdState)9);
    } else
        EnterCrowdState((EBoastingCrowdState)0);
}