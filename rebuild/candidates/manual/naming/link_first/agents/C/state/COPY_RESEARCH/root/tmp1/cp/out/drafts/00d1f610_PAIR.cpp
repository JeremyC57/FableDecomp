// NScript::CQ_BreakSiegeScript::CBanditAttacker::Main() -- Break-Siege bandit attacker: look up "MB_HeroTalksToChief", hold an alive filter over Me, wait for HeroLetInTown and StartSecondWave, take Me under scripted control (priority 3), set Me's combat break-off range from the script def, then (until BanditLeaderFree) keep running Me to "ImprisonedBanditLeader" while it is more than 5 units away; finally flag BanditLeaderFree, release scripting, make Me follow the leader and idle
// Leaf: ?Main@CBanditAttacker@CQ_BreakSiegeScript@NScript@@EAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Revisit: inline-depth -- byte-exact, but reached with #pragma inline_depth regions retail most likely never wrote; redo pragma-free once the retail mechanism is found (owner 2026-11-02; docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D1F610, 757 bytes (768 with padding); entity-script vtable slot 1 (Main).
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, CScriptThing copy ctor 0x004ABE90 /
//   ~CScriptThing 0x004AA840 (out-of-line copy) / ~CBaseClass 0x0099A2E0, CEntityScriptBase::SetPredicate 0x00F35B10 /
//   IsActiveThreadTerminating 0x00F35B30, handle (vtable 0x0127094C) ctor 0x007E72A0 (out of line in this module) /
//   IsValid 0x00CD23B9 / Release 0x00CD2770 / MoveToThing 0x007E7300 / IsPerformingScriptTask 0x007E7450 / dtor
//   0x007E74D0, IsDistanceBetweenThingsOver 0x00CBE3EA (__fastcall), operator delete 0x00BFE9BC;
//   CGameScriptInterface slots 7 NewScriptFrame, 8 StartScriptingEntity, 72 GetThingWithScriptName,
//   229 EntityFollowThing, 817 SetCombatNearbyBreakOffRange (CScriptThing by value). Script def global 0x0143E90C.
//   Literals "MB_HeroTalksToChief" 0x012CB040, "ImprisonedBanditLeader" 0x012CAD60.
// Layout: Ego_r.pdb CBanditAttacker (32 bytes): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14
//   (CQ_BreakSiegeScript: retail = PDB - 0x14, so BanditLeaderFree +0x4c, StartSecondWave +0x4f, HeroLetInTown +0x51),
//   PMasterData +0x18, HeroHitMe +0x1c.
// Shape: CScriptThing has an INLINE destructor (VC7.1 expands it at the first return only, as in the landed
//   CTrophiesBriarTrophy); the filter member is a plain CScriptThing, and `#pragma inline_depth(0)` around the filter
//   class keeps its member destruction an out-of-line call to ~CScriptThing (retail calls 0x004AA840 there).
// Naming wave 35: identity reg 00d1d2fe "BanditAttacker" in 00d1d100; Alloc 00d1f510; vtable 012cb024 slot 1; PDB ?Main@CBanditAttacker@CQ_BreakSiegeScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CBanditAttacker::Main (wave3/labels_alloc.tsv); PDB ?Main@CBanditAttacker@CQ_BreakSiegeScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CBanditAttacker@@QAEXXZ`; this source now defines the PDB member (outer stand-in CQ_BreakSiegeScript moved into NScript); same bytes.
namespace NScript { class CPredicateBase; }
#include "engine/C3DVector.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"                              // CCharString (agentNF60: was a local stand-in)
void operator delete(void* p);                          // 0x00BFE9BC (MSVCR71)
#include "engine/CCountedPointer.h"
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
#include "engine/fable_slot_types.h"
class CScriptThing : public CBaseClass { public:                           // vtable 0x01238C8C, 12 bytes

    CCountedPointer<CScriptThing> PImp;               // +0x04
    CScriptThing(const CScriptThing& other);            // 0x004ABE90
    virtual ~CScriptThing();                            // 0x004AA840, expanded in the deleting destructor 0x004AB170
public:
#define FABLE_SLOT_FIRST 1
#define FABLE_SLOT_LAST 78
#include "engine/CScriptThingSlots.h"
};
inline CScriptThing::~CScriptThing() { }
enum EScriptEntityMoveType { SCRIPT_ENTITY_MOVE_TYPE_WALK };
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_NONE };
enum ETextGroupSelectionMethod { TEXT_GROUP_SELECTION_RANDOM };
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"                       // : CBaseClass, vtable 0x0129A7D8 (~ slot 0, Validate slot 1)
struct CCountedPointerWords {
    void* Data;
    void* Info;
    CCountedPointerWords() : Data(0), Info(0) { }
};
#include "engine/CScriptGameResourceObjectBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
#include "engine/CPredicateBase.h"
namespace NScript {
class CIsThingAlive : public NScript::CPredicateBase { public:                                 // vtable 0x012C32F0: a filter holding a script thing
    CScriptThing    m_thing;                              // +0x04
    CIsThingAlive(const CScriptThing& thing) : m_thing(thing) { }
    virtual bool operator()() const;
    virtual CPredicateBase* Clone() const;
    virtual ~CIsThingAlive() { }
};
}
using NScript::CIsThingAlive;
class CScriptBase;
class CPersistContext;
class CEntityScriptBase {
public:
    virtual ~CEntityScriptBase();     // 0x00F35B40; the seven slots of the class table 0x012C3224
    virtual void Main() = 0;
    virtual void Init();
    virtual CScriptBase* GetParentScript() const = 0;
    virtual void OnPersist(CPersistContext&);
    virtual void OnPredicateFail();
    virtual void OnInterrupted();
 public:                             // retail 0x14 bytes
    
    CGameScriptInterface* Game;                        // +0x04
    CScriptThing          Me;                          // +0x08
    bool IsActiveThreadTerminating() const;            // 0x00F35B30
public:
    void SetPredicate(const NScript::CPredicateBase&);   // 0x00F35B10
};
bool __fastcall IsDistanceBetweenThingsOver(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE3EA
// agentNF60: the local CScriptDef model named these members descriptively; engine/CScriptDef.h (Ego_r / FableWin names at the
//   retail offsets) names them: BanditAttackerBreakOffRange -> BS_BanditAwarenessRange (+0xb8c).
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/fable_script_def_global.h"          // pGlobalScriptDef 0x0143E90C (CDefPointer<const CScriptDef>; agentNF60: was a local CScriptDef model and `CScriptDef* pGlobalScriptDef`)
namespace NScript {
class CQ_BreakSiegeScript {
public:
    unsigned char _pad[0x4c];
    bool BanditLeaderFree;                             // +0x4c
    bool BanditSiegeStart;                             // +0x4d
    bool HasFirstWaveAttacked;                         // +0x4e
    bool StartSecondWave;                              // +0x4f
    bool BanditsAttackHero;                            // +0x50
    bool HeroLetInTown;                                // +0x51
public:
    class CBanditAttacker;           // the entity class below (naming wave 35)
};
}
using NScript::CQ_BreakSiegeScript;
namespace NScript {
class CQ_BreakSiegeScript::CBanditAttacker : public CEntityScriptBase {
public:
    CQ_BreakSiegeScript* ParentClass;                  // +0x14
    void*                PMasterData;                  // +0x18 CQ_SunnyvaleMasterData*
    bool                 HeroHitMe;                    // +0x1c
private:
    virtual void Main();                          // PDB ?Main@CBanditAttacker@CQ_BreakSiegeScript@NScript@@EAEXXZ
    virtual void Init();
    virtual void OnPredicateFail();
public:
    virtual CScriptBase* GetParentScript() const;
};
}

// Fidelity: scaffolding, not retail. In Fable.exe's object other scripts used the handle before this Main; here this helper does.
namespace {
void UseScriptedThingHandle() { CScriptGameResourceObjectScriptedThingBase handle; }
}
// Fidelity: scaffolding, not retail. In Fable.exe's object an earlier script used the predicate before this one; here this helper does.
namespace {
void* MakePredicate(const CScriptThing& thing) { return new NScript::CIsThingAlive(thing); }
}
inline void NScript::CQ_BreakSiegeScript::CBanditAttacker::Main()
{
    CScriptThing chief = Game->GetThingWithScriptName("MB_HeroTalksToChief");
    SetPredicate(CIsThingAlive(Me));
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    while (!ParentClass->HeroLetInTown) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    while (!ParentClass->StartSecondWave) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    CScriptGameResourceObjectScriptedThingBase scripted;
    if (scripted.IsValid())
        scripted.Release();
    while (!Game->StartScriptingEntity(Me, scripted, (EScriptAIPriority)3)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->SetCombatNearbyBreakOffRange(Me, pGlobalScriptDef->BS_BanditAwarenessRange);
    CScriptThing leader = Game->GetThingWithScriptName("ImprisonedBanditLeader");
    while (IsDistanceBetweenThingsOver(Me, leader, 5.0f) && !ParentClass->BanditLeaderFree) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
        if (!scripted.IsPerformingScriptTask()) {
            if (IsActiveThreadTerminating())
                return;
            scripted.MoveToThing(leader, 0.0f, (EScriptEntityMoveType)1, false, true, false, true);
        }
    }
    if (IsActiveThreadTerminating())
        return;
    ParentClass->BanditLeaderFree = true;
    if (scripted.IsValid())
        scripted.Release();
    Game->EntityFollowThing(Me, leader, 1.0f, true);
    do {
        Game->NewScriptFrame();
    } while (!IsActiveThreadTerminating());
}

// Fidelity: scaffolding, not retail. Main is an inline function of its class (FableWin.pdb: a line of a header); this helper makes an object, so that the compiler writes the class table and Main.
namespace {
void* MakeEntity(const NScript::CQ_BreakSiegeScript::CBanditAttacker& other) { return new NScript::CQ_BreakSiegeScript::CBanditAttacker(other); }
}
