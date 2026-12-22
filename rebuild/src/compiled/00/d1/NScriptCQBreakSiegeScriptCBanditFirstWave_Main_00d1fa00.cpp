// NScript::CQ_BreakSiegeScript::CBanditFirstWave::Main() -- Break-Siege first-wave bandit: hold an alive filter over Me, take Me under scripted control (priority 3), set Me's combat break-off range from the script def, then (until BanditLeaderFree) keep running Me to "ImprisonedBanditLeader" while it is more than 5 units away; finally flag BanditLeaderFree, release scripting, make Me follow the leader and idle
// Leaf: ?Main@CBanditFirstWave@CQ_BreakSiegeScript@NScript@@EAEXXZ
// Inline-budget: #pragma inline_depth(1) round the constructor and (0) round the destructor of the filter CIsThingAlive -- retail calls 0x004ABE90 and 0x004AA840 there and expands the copy at the by-value call; plain inline and /d2inlT20 to 145, /d2inlS5 to 25 do not split them so.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D1FA00, 557 bytes (560 with padding); entity-script vtable slot 1 (Main).
// Callees: CScriptThing copy ctor 0x004ABE90 (filter member) / ~CScriptThing 0x004AA840, CEntityScriptBase::SetPredicate
//   0x00F35B10 / IsActiveThreadTerminating 0x00F35B30, CBaseObject ctor 0x0099A380, handle (vtable 0x0127094C) IsValid
//   0x00CD23B9 / Release 0x00CD2770 / MoveToThing 0x007E7300 / IsPerformingScriptTask 0x007E7450 / dtor 0x007E74D0,
//   CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, IsDistanceBetweenThingsOver 0x00CBE3EA (__fastcall);
//   CGameScriptInterface slots 7 NewScriptFrame, 8 StartScriptingEntity, 72 GetThingWithScriptName, 229 EntityFollowThing,
//   817 SetCombatNearbyBreakOffRange (CScriptThing by value: the copy is expanded inline, CBase vtable
//   0x01231710 then CScriptThing 0x01238C8C, AddRef; its temporary is built
//   straight into the argument slot). Script def global 0x0143E90C. Literal "ImprisonedBanditLeader" 0x012CAD60.
// Layout: Ego_r.pdb CBanditFirstWave: CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14 (CQ_BreakSiegeScript,
//   retail = PDB - 0x14: BanditLeaderFree +0x4c), PMasterData +0x18.
// Shape: the tail of the sibling CBanditAttacker::Main (0x00D1F610); the filter member is a plain CScriptThing (out-of-line
//   copy ctor 0x004ABE90 / dtor 0x004AA840); the by-value argument copy is the same constructor, expanded.
// Naming wave 35: identity reg 00d1d491 "BanditFirstWave" in 00d1d100; Alloc 00d1f910; vtable 012cb054 slot 1; PDB ?Main@CBanditFirstWave@CQ_BreakSiegeScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CBanditFirstWave::Main (wave3/labels_alloc.tsv); PDB ?Main@CBanditFirstWave@CQ_BreakSiegeScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CBanditFirstWave@@QAEXXZ`; this source now defines the PDB member (outer stand-in CQ_BreakSiegeScript moved into NScript); same bytes.
// Model (2026-12-22, kit B_DELDTOR_3): CScriptThing is the shared engine/CScriptThing.h with all 79 slots of the table 0x01238C8C (was a local model with one slot and a tagged copy constructor); the copy constructor 0x004ABE90 is expanded at the by-value call and called in the filter's constructor. The local NScript::CIsThingAlive has the three slots of 0x012C32F0.
namespace NScript { class CPredicateBase; }
#include "engine/C3DVector.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"                              // CCharString (agentNF60: was a local stand-in)
void operator delete(void* p);                          // 0x00BFE9BC (MSVCR71)
#include "engine/CCountedPointer.h"
#include "engine/CBaseClass.h"                          // vtable 0x01231710; ~CBaseClass 0x0099A2E0 (was a row-local struct CBase)
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"                        // vtable 0x01238C8C (was a row-local model with one slot)
inline CScriptThing::~CScriptThing() { }                // 0x004AA840, expanded in the deleting destructor 0x004AB170
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }   // 0x004ABE90, expanded at the by-value call site
enum EScriptEntityMoveType { SCRIPT_ENTITY_MOVE_TYPE_WALK };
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
#include "engine/CGameScriptInterface.h"
namespace NScript {
class __declspec(novtable) CPredicateBase                // class table 0x012C2FF4; no unit of its own stores it here
{
public:
    virtual bool operator()() const = 0;                // slot 0
    virtual CPredicateBase* Clone() const = 0;          // slot 1
};
}
namespace NScript {
class CIsThingAlive : public NScript::CPredicateBase { public:                                 // vtable 0x012C32F0: a filter holding a script thing
    CScriptThing    m_thing;                              // +0x04
    CIsThingAlive(const CScriptThing& thing);
    virtual bool operator()() const;                    // slot 0  0x00CDF120
    virtual CPredicateBase* Clone() const;              // slot 1  0x00CDF130
    virtual ~CIsThingAlive();
};
}
using NScript::CIsThingAlive;
#pragma inline_depth(1)
inline CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : m_thing(thing) { }   // the copy 0x004ABE90 is called here
#pragma inline_depth(0)
inline CIsThingAlive::~CIsThingAlive() { }                                    // the destructor 0x004AA840 is called here
#pragma inline_depth()
class CEntityScriptBase { public:                             // retail 0x14 bytes
    virtual void e00();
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
public:
    class CBanditFirstWave;          // the entity class below (naming wave 35)
};
}
using NScript::CQ_BreakSiegeScript;
namespace NScript {
class CQ_BreakSiegeScript::CBanditFirstWave : public CEntityScriptBase {
public:
    CQ_BreakSiegeScript* ParentClass;                  // +0x14
    void*                PMasterData;                  // +0x18 CQ_SunnyvaleMasterData*
private:
    virtual void Main();                          // PDB ?Main@CBanditFirstWave@CQ_BreakSiegeScript@NScript@@EAEXXZ
};
}

void NScript::CQ_BreakSiegeScript::CBanditFirstWave::Main()
{
    {
        CIsThingAlive filter(Me);
        SetPredicate(filter);
    }
    Game->NewScriptFrame();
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