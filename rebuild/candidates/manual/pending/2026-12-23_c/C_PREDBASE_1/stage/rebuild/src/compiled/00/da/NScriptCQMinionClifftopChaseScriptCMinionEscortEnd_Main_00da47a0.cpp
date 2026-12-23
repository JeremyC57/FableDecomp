// NScript::CQ_MinionClifftopChaseScript::CMinionEscortEnd::Main() -- the clifftop-chase escort's final stand: alive-filter over Me, take scripting control of Me, turn it to face the hero, wait until it is aware of the hero, then make the hero its target and an attention-grabbing opinion source, release control and idle until done
// Leaf: ?Main@CMinionEscortEnd@CQ_MinionClifftopChaseScript@NScript@@EAEXXZ
// Plan phase 5 (2026-11-05), CScriptThing wave: the local CScriptThing stand-in replaced by the shared engine/CScriptThing.h under FABLE_RETAIL_NSCRIPT (RTTI CScriptThing : CBaseClass, vtable 0x01238C8C, PImp +0x04; ~CScriptThing 0x004AA840 and the copy 0x004ABE90 declared out of line). Also: the engine/CCountedPointer.h include moved up to the header include (the header needs it first).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00DA47A0, length 371 bytes (padded to 384), `ret`.
// Callees: as the landed sibling CMinionEscort::Main 0x00DA45C0 (same TU): CScriptThing copy ctor 0x004ABE90 / dtor 0x004AA840 in the
//   CIsThingAlive filter (vtable 0x012C32F0), filter registration 0x00F35B10, IsDone 0x00F35B30; the scripted-thing handle as the
//   landed CUndeadRisingZombieAttacker::Main 0x00E0CFF0: CBaseObject ctor 0x0099A380, IsValid 0x00CD23B9, Release 0x00CD2770,
//   destructor 0x007E74D0 (vtable 0x0127094C); CScriptThing virtual slot 16 (+0x40) IsAwareOfHero 0x004AAAC0.
// CGameScriptInterface virtuals: NewScriptFrame 7, StartScriptingEntity 8 (priority 4), GetHero 70, GiveThingBestEnemyTarget 451,
//   EntitySetFacingAngleTowardsThing 475, OpinionSourceSetAsAttentionGrabbing 625 (+0x9c4, 0x0089C510; manifest name).
// Layout: CEntityScriptBase {vptr, Game +4, Me +8}.
// Shape: the handle is a function-scope local destroyed once at the merged exit; every early `return` after a frame shares it;
//   the facing/target calls fetch the interface vtable before the inner GetHero (VC evaluates the callee first).
// Naming wave 35: identity reg 00da35c4 "MinionEscortEnd" in 00da34b0; Alloc 00da4690; vtable 012d743c slot 1; PDB ?Main@CMinionEscortEnd@CQ_MinionClifftopChaseScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CMinionEscortEnd::Main (wave3/labels_alloc.tsv); PDB ?Main@CMinionEscortEnd@CQ_MinionClifftopChaseScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CMinionEscortEnd@@QAEXXZ`; this source now defines the PDB member (class model unchanged); same bytes.
namespace NScript { class CPredicateBase; }
class CCharString { public:
    void* m_pData;
    ~CCharString();                           // 0x0099EAE0
};

#define FABLE_RETAIL_NSCRIPT
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"

void operator delete(void* p);                         // 0x00BFE9BC (MSVCR71)
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"                       // : CBaseClass, vtable 0x0129A7D8 (~ slot 0, Validate slot 1)
#include "engine/CScriptGameResourceObjectBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_4 = 4 };

// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"

#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE
#include "engine/CPredicateBase.h"
namespace NScript {
class CIsThingAlive : public NScript::CPredicateBase { public:                         // vtable 0x012C32F0: a filter holding a script thing
    CScriptThing m_thing;                     // +0x04
    CIsThingAlive(const CScriptThing& thing) : m_thing(thing) { }
    virtual bool operator()() const;
    virtual CPredicateBase* Clone() const;
    virtual ~CIsThingAlive() { }
};
}
using NScript::CIsThingAlive;

class CEntityScriptBase
{
public:
    virtual void v00();
public:
    bool IsActiveThreadTerminating() const;   // 0x00F35B30
    void SetPredicate(const NScript::CPredicateBase&);   // 0x00F35B10
};

namespace NScript {
class CQ_MinionClifftopChaseScript {    // the PDB owner script; only its nested entity class is modelled here
public:
    class CMinionEscortEnd;
};
}
using NScript::CQ_MinionClifftopChaseScript;
namespace NScript {
class CQ_MinionClifftopChaseScript::CMinionEscortEnd : public CEntityScriptBase {
public:
    CGameScriptInterface* Game;               // +0x04
    CScriptThing          Me;                 // +0x08
private:
    virtual void Main();                          // PDB ?Main@CMinionEscortEnd@CQ_MinionClifftopChaseScript@NScript@@EAEXXZ
};
}

void NScript::CQ_MinionClifftopChaseScript::CMinionEscortEnd::Main()
{
    {
        CIsThingAlive filter(Me);
        SetPredicate(filter);
    }
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    CScriptGameResourceObjectScriptedThingBase handle;
    if (handle.IsValid())
        handle.Release();
    while (!Game->StartScriptingEntity(Me, handle, SCRIPT_AI_PRIORITY_4)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->EntitySetFacingAngleTowardsThing(Me, Game->GetHero(), false);
    while (!Me.IsAwareOfHero()) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->GiveThingBestEnemyTarget(Me, Game->GetHero());
    Game->OpinionSourceSetAsAttentionGrabbing(Me, true);
    handle.Release();
    do {
        Game->NewScriptFrame();
    } while (!IsActiveThreadTerminating());
}