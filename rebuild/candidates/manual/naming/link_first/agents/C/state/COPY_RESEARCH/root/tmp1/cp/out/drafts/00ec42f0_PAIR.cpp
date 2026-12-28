// NScript::CV_RockTrollFirstEncounterScript::CM_RTFERockTrollTrigger::Main() -- rock-troll trigger marker: alive filter on Me; unless the quest already spawned the troll, wait until the hero comes within the script def's trigger distance, then create the standing rock troll ("RTFE_RockTroll") at the "M_RTFERockTrollSpawnPos" marker, flag it spawned and remove this trigger
// Leaf: ?Main@CM_RTFERockTrollTrigger@CV_RockTrollFirstEncounterScript@NScript@@EAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Member accesses x/y/z respelled to the PDB X/Y/Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00EC42F0, length 412 bytes (+ int3 padding).
// Callees: CScriptThing(const CScriptThing&) @ 0x004ABE90 / ~CScriptThing @ 0x004AA840; the CIsThingAlive filter (vtable 0x012C32F0,
//   destructor 0x00E241B0) registered @ 0x00F35B10; IsDone @ 0x00F35B30; IsDistanceBetweenThingsUnder @ 0x00CBE2FF (`__fastcall`);
//   CCharString(const char*, long) @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0 ("M_RTFERockTrollSpawnPos" 0x012F16AC, "RTFE_RockTroll"
//   0x012F1644, "CREATURE_ROCK_TROLL_START_STANDING" 0x012F1688); CGameScriptInterface slots 7 NewScriptFrame, 70 GetHero,
//   72 GetThingWithScriptName, 91 CreateCreature, 108 RemoveThing. Script def @ 0x0143E90C (trigger distance +0x72c); zero vector
//   @ 0x0143E8E0 (the inline CScriptThing::GetPos).
// Layout: the entity-script base {vptr, Game +4, Me +8} with the quest object at +0x14 (spawned flag +0x4e), as the landed
//   CUndeadSoldier::Main 0x00D88F90 and CHTG_AmbushPointCond::Main 0x00D73970.
// Shape: the scoped filter object of the landed entity-script Mains; the creature's two names are implicit conversion temporaries; the in-loop
//   IsDone exit jumps to one shared `done:` return at the end, which moves the destroy-spawnPos exit block below the inline GetPos
//   ternary as in retail (a plain in-loop `return` keeps it inline after the post-loop IsDone test).
//   built before the position argument; the CreateCreature result is a discarded temporary (it reuses the filter's slot).
// Naming wave 35: identity reg 00ec3e6c "M_RTFERockTrollTrigger" in 00ec3d40; Alloc 00ec41f0; vtable 012f166c slot 1; PDB ?Main@CM_RTFERockTrollTrigger@CV_RockTrollFirstEncounterScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CM_RTFERockTrollTrigger::Main (wave3/labels_alloc.tsv); PDB ?Main@CM_RTFERockTrollTrigger@CV_RockTrollFirstEncounterScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CM_RTFERockTrollTrigger@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic)); same bytes.
#ifndef FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_NSCRIPT
#endif
#ifndef FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING
#endif
#include "engine/C3DVector.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
inline const C3DVector& CScriptThing::GetPos() const { if (PImp.IsNull()) return NullCoord; return PImp->GetPos(); }   // 0x004AA980
#include "engine/CIsThingAlive.h"
#include "fable_compiler.h"
namespace NScript { class CPredicateBase; }
#include "fable_string.h"                              // CCharString (agentNF60: was a local stand-in)
#include "engine/C3DVector.h"

bool __fastcall IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#include "engine/CGameScriptInterface.h"
#include "engine/CPredicateBase.h"
namespace NScript {

}
using NScript::CIsThingAlive;
// agentNF60: the local CScriptDef model named these members descriptively; engine/CScriptDef.h (Ego_r / FableWin names at the
//   retail offsets) names them: RockTrollTriggerDistance -> RockTrollTriggerProximity (+0x72c).
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/fable_script_def_global.h"          // pGlobalScriptDef 0x0143E90C (CDefPointer<const CScriptDef>; agentNF60: was a local CScriptDef model and `CScriptDef* pGlobalScriptDef`)
inline CScriptThing::~CScriptThing() { }   // 0x004AA840
struct CQ_RTFEScript {
    unsigned char _pad[0x4e];
    bool          RockTrollSpawned;                // +0x4e (descriptive)
};

class CScriptBase;
class CPersistContext;
class CGameScriptInterface;
class CEntityScriptBase
{
public:
    virtual ~CEntityScriptBase();     // 0x00F35B40; the seven slots of the class table 0x012C3224
    virtual void Main() = 0;
    virtual void Init();
    virtual CScriptBase* GetParentScript() const = 0;
    virtual void OnPersist(CPersistContext&);
    virtual void OnPredicateFail();
    virtual void OnInterrupted();

       // retail slot 0 (the stand-in is polymorphic, as retail: the vptr moves here)

public:
    bool IsActiveThreadTerminating() const;   // 0x00F35B30
    void SetPredicate(const NScript::CPredicateBase&);   // 0x00F35B10
public:
    CGameScriptInterface* Game;
    CScriptThing Me;
};

namespace NScript {
class CV_RockTrollFirstEncounterScript {    // the PDB owner script; only its nested entity class is modelled here
public:
    class CM_RTFERockTrollTrigger;
};
}
using NScript::CV_RockTrollFirstEncounterScript;
namespace NScript {
class CV_RockTrollFirstEncounterScript::CM_RTFERockTrollTrigger : public CEntityScriptBase {
public:
                              // +0x08
    CQ_RTFEScript*        ParentClass;             // +0x14
private:
    virtual void Main();                          // PDB ?Main@CM_RTFERockTrollTrigger@CV_RockTrollFirstEncounterScript@NScript@@EAEXXZ
    virtual void Init();
    virtual void OnPersist(CPersistContext&);
    virtual void OnPredicateFail();
public:
    virtual CScriptBase* GetParentScript() const;
};
}

inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
// Fidelity: scaffolding, not retail. In Fable.exe's object an earlier script used the predicate before this one; here this helper does.
namespace {
void* MakePredicate(const CScriptThing& thing) { return new NScript::CIsThingAlive(thing); }
}
// Inline-budget: inline_depth(0) at the end of the predicate's block: Fable.exe calls ~CIsThingAlive there (0x00E241B0). In its object the destructor stood compiled since CTraderToEscort::Main 0x00E20600, too large to be expanded; in this small file it does not.
inline void NScript::CV_RockTrollFirstEncounterScript::CM_RTFERockTrollTrigger::Main()
{
    {
        CIsThingAlive filter(Me);
        SetPredicate(filter);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    if (ParentClass->RockTrollSpawned)
        return;
    if (IsActiveThreadTerminating())
        return;
    CScriptThing spawnPos = Game->GetThingWithScriptName("M_RTFERockTrollSpawnPos");
    while (!IsDistanceBetweenThingsUnder(Game->GetHero(), Me, pGlobalScriptDef->RockTrollTriggerProximity)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            goto done;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->CreateCreature("CREATURE_ROCK_TROLL_START_STANDING", spawnPos.GetPos(), "RTFE_RockTroll", false);
    ParentClass->RockTrollSpawned = true;
    Game->RemoveThing(Me, false, true);
    return;
done:
    return;
}

// Fidelity: scaffolding, not retail. Main is an inline function of its class (FableWin.pdb: a line of a header); this helper makes an object, so that the compiler writes the class table and Main.
namespace {
void* MakeEntity(const NScript::CV_RockTrollFirstEncounterScript::CM_RTFERockTrollTrigger& other) { return new NScript::CV_RockTrollFirstEncounterScript::CM_RTFERockTrollTrigger(other); }
}
