// CTCCreatureGroupBoastingCrowd::~CTCCreatureGroupBoastingCrowd() -- while its hero is still alive: leave the crowd states, clear every opinion source the crowd pushed on the hero, and drop the hero's boast (interface 0x73); then the hero pointer and the creature-group base go
// Leaf: ??1CTCCreatureGroupBoastingCrowd@@UAE@XZ
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). By-value members re-padded to the header layout (re-padded by-value maps +8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00784BD0, 196 bytes (plain `ret`). Vtable 0x0126B5DC.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CTCCreatureGroupBoastingCrowd::EnterCrowdState(long) @ 0x00784260,
// CTCBase::GetWorld() @ 0x00686A70, COpinionReactionManager::ClearOpinionSource(CThing*, bool) @ 0x007008C0, CVectorMap<
// ETCInterfaceType, CTCBase*>::LowerBound @ 0x0040F020, the interface-0x73 component's boast removal @ 0x00783240 (manifest
// "CTCCreatureGroupBoastingCrowd_RemoveBoast"; named descriptively), ~CBaseIntelligentPointer @ 0x00A01C10, ~CTCCreatureGroup
// @ 0x004E5C71 (out of line: destroys the member map, then ~CTCBase; manifest label "_Dest_val<...>" is propagated).
// Layout: local model -- engine/CTCCreatureGroupBoastingCrowd.h is Ego_r.pdb (PHero +0x28, HeroOpinionSourcesPushed +0x40); the
// retail CTCCreatureGroup base is 0x24 bytes (its STLport map is 12 bytes), so PHero sits at +0x24 and the pushed-source count
// at +0x3c. CWorld's opinion reaction manager +0x74; CThing bitset +0x20 (0x73 = bit 19 of the +0x2c word), dead bit +0x91.
// Shape: a user destructor (own vtable store first); the manager is read into a named local before ClearOpinionSource's pushes;
// the count loop is `while (count > 0) { ...; --count; }` (rotated, the decrement stored then tested); the boast component is
// a named local loaded before its argument's GetPItem; the hero pointer member has no destructor of its own.
class CTCBase;
#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"

class COpinionReactionManager { public:
    void ClearOpinionSource(CThing& thing, bool flag);  // 0x007008C0
};
class CWorld { public:
    unsigned char            _pad00[0x74];
    COpinionReactionManager* OpinionReactionManager;    // +0x74
};
struct CTCBoastComponent {                              // the hero's interface-0x73 component
};
class CTCBase { public:
    virtual ~CTCBase();
    CThing* ParentThing;                                // +0x04
    bool    ToBeRemoved;                                // +0x08
    bool    IsInGlobalUpdateTCs;                        // +0x09
protected:
    CWorld& GetWorld() const;   // 0x00686A70
};
class CTCCreatureGroup : public CTCBase { public:                     // retail 0x24 bytes
    unsigned long MemberCount;                          // +0x0c
    unsigned long ActiveMemberCount;                    // +0x10
    bool          ShutdownOnEmpty;                      // +0x14
    void*         Members[3];                           // +0x18 STLport map (12 bytes)
    virtual ~CTCCreatureGroup();                        // 0x004E5C71
};
class CTCCreatureGroupBoastingCrowd : public CTCCreatureGroup { public:   // vtable 0x0126B5DC
    CIntelligentPointer<CThing> PHero;                          // +0x24 (PDB +0x28)
    long CrowdState;                                    // +0x2c
    long CurrentEncouragementState;                     // +0x30
    bool HeroBoasted;                                   // +0x34
    bool HeroMadeGoodBoast;                             // +0x35
    long CurrentOpinionDeedHandle;                      // +0x38
    long HeroOpinionSourcesPushed;                      // +0x3c (PDB +0x40)
    long FrameToClearRemainingOpinionSources;           // +0x40
    long FrameToLeavePostBoastState;                    // +0x44
    enum EBoastingCrowdState { EBCS_FORCE_LONG = 0x7fffffff };   // nested (both PDBs: W4EBoastingCrowdState@1@); the states stay the landed numbers
private:
    // Naming (N3 S1_ECS): Ego_r + FableWin ?EnterCrowdState@CTCCreatureGroupBoastingCrowd@@AAEXW4EBoastingCrowdState@1@@Z (private, nested enum).
    void EnterCrowdState(EBoastingCrowdState state);   // 0x00784260
public:
    virtual ~CTCCreatureGroupBoastingCrowd();
};

// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x00783240 ?OnKillCrowd@CTCBoastingCrowdControl@@QAEXAAVCThing@@@Z (was ?RemoveBoast@CTCBoastComponent@@QAEXPAVCThing@@@Z)
class CTCBoastingCrowdControl { public: void OnKillCrowd(CThing&); };
CTCCreatureGroupBoastingCrowd::~CTCCreatureGroupBoastingCrowd()
{
    if (PHero.Get() && !PHero.Get()->IsDead()) {
        EnterCrowdState((EBoastingCrowdState)0);
        while (HeroOpinionSourcesPushed > 0) {
            COpinionReactionManager* manager = GetWorld().OpinionReactionManager;
            manager->ClearOpinionSource(*PHero.Get(), true);
            --HeroOpinionSourcesPushed;
        }
        CThing* hero = PHero.Get();
        if (hero->HasTC(TCI_BOASTING_CROWD_CONTROL)) {
            CTCBoastComponent* boast = (CTCBoastComponent*)((CTCBoastComponent*)&hero->GetTC(TCI_BOASTING_CROWD_CONTROL));
            reinterpret_cast<CTCBoastingCrowdControl*>(boast)->OnKillCrowd(*(PHero.Get()));
        }
    }
}