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
#include "fable_compiler.h"
namespace NScript { class CPredicateBase; }
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"                              // CCharString (agentNF60: was a local stand-in)
#include "engine/C3DVector.h"
class CCPPointerInfo;
class CScriptThing { public:                              // vtable 0x01238C8C, 12 bytes
protected:
    static C3DVector NullCoord;                        // 0x0143E8E0 ?NullCoord@CScriptThing@@1VC3DVector@@A (Ego_r.pdb; engine/CScriptThing.h)
public:
    virtual void v00() const; virtual void v01() const; virtual void v02() const; virtual void v03() const;
    virtual void v04() const; virtual void v05() const;
    // NF326 one-definition respell: the body in the shape of the self row 0x004AA980 (retail's out-of-line copy), so this TU's pick-any COMDAT equals it.
    virtual FABLE_FORCEINLINE const C3DVector& GetPos() const   // slot 6 (+0x18), 0x004AA980
    { CScriptThing* imp = PImp_Data; if (imp == 0) return NullCoord; return imp->GetPos(); }
    CScriptThing*   PImp_Data;                     // +0x04
    CCPPointerInfo* PImp_Info;                     // +0x08
    CScriptThing(const CScriptThing& other);       // 0x004ABE90
    virtual ~CScriptThing();                               // 0x004AA840
};
bool __fastcall IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE
#include "engine/CPredicateBase.h"
namespace NScript {
class CIsThingAlive : public NScript::CPredicateBase { public:                             // vtable 0x012C32F0: a filter holding a script thing
    CScriptThing m_thing;                          // +0x04
    CIsThingAlive(const CScriptThing& thing) : m_thing(thing) { }
    virtual bool operator()() const;
    virtual CPredicateBase* Clone() const;
    virtual ~CIsThingAlive();                              // 0x00E241B0 (out of line in this module)
};
}
using NScript::CIsThingAlive;
// agentNF60: the local CScriptDef model named these members descriptively; engine/CScriptDef.h (Ego_r / FableWin names at the
//   retail offsets) names them: RockTrollTriggerDistance -> RockTrollTriggerProximity (+0x72c).
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/fable_script_def_global.h"          // pGlobalScriptDef 0x0143E90C (CDefPointer<const CScriptDef>; agentNF60: was a local CScriptDef model and `CScriptDef* pGlobalScriptDef`)
struct CQ_RTFEScript {
    unsigned char _pad[0x4e];
    bool          RockTrollSpawned;                // +0x4e (descriptive)
};

class CEntityScriptBase
{
    virtual ~CEntityScriptBase();   // retail slot 0 (the stand-in is polymorphic, as retail: the vptr moves here)

public:
    bool IsActiveThreadTerminating() const;   // 0x00F35B30
    void SetPredicate(const NScript::CPredicateBase&);   // 0x00F35B10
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
        CGameScriptInterface* Game;                    // +0x04
    CScriptThing          Me;                      // +0x08
    CQ_RTFEScript*        ParentClass;             // +0x14
private:
    virtual void Main();                          // PDB ?Main@CM_RTFERockTrollTrigger@CV_RockTrollFirstEncounterScript@NScript@@EAEXXZ
};
}

void NScript::CV_RockTrollFirstEncounterScript::CM_RTFERockTrollTrigger::Main()
{
    {
        CIsThingAlive filter(Me);
        SetPredicate(filter);
    }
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