// NScript::CV_AssassinAttacksScript::CAttackingAssassin::Main() -- an attacking assassin: alive filter on Me, take scripted control (priority 3, retried each frame), make Me the hero's enemy and follow the hero; the first time, wait until the hero is within the quest's shout distance, shout a random assassin taunt and stop following; then idle until the script is done
// Leaf: ?Main@CAttackingAssassin@CV_AssassinAttacksScript@NScript@@EAEXXZ
// Plan phase 5 (2026-11-05), CScriptThing wave: the local CScriptThing stand-in replaced by the shared engine/CScriptThing.h under FABLE_RETAIL_NSCRIPT (RTTI CScriptThing : CBaseClass, vtable 0x01238C8C, PImp +0x04; ~CScriptThing 0x004AA840 and the copy 0x004ABE90 declared out of line). Also: the engine/CCountedPointer.h include moved up to the header include (the header needs it first).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E383A0, length 541 bytes; entity-script vtable slot 1 (Main).
// Callees: CScriptThing copy @ 0x004ABE90, ~CIsThingAlive @ 0x00E241B0 (out of line here), SetPredicate @ 0x00F35B10,
//          IsDone @ 0x00F35B30, CBaseObject ctor @ 0x0099A380, the scripted-thing handle's IsValid @ 0x00CD23B9 /
//          Release @ 0x00CD2770 / FollowThing @ 0x007E7320 / StopFollowingThing @ 0x007E7330 / destructor @ 0x007E74D0,
//          IsDistanceBetweenThingsUnder @ 0x00CBE2FF, rand @ 0x00BFEB16, CDefString::GetString() 0x00415D70,
//          ~CCharString @ 0x0099EAE0; CGameScriptInterface slots 7, 8, 70 GetHero, 597 EntitySetThingAsEnemyOfThing,
//          690 PlaySoundOnThing. Quest globals 0x0143E90C: shout distance +0x3a0 (long), taunt vector +0x3ac/+0x3b0.
// Layout: CEntityScriptBase {vptr, Game +4, Me +8} + ParentClass +0x14, PMasterData +0x18, a "taunted" flag +0x1c; the
//         model is the landed CChasingScreamer::Main 0x00E1AF30.
// Naming wave 35: identity reg 00e3787f "AttackingAssassin" in 00e377d0; Alloc 00e382c0; vtable 012e36e8 slot 1; PDB ?Main@CAttackingAssassin@CV_AssassinAttacksScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CAttackingAssassin::Main (wave3/labels_alloc.tsv); PDB ?Main@CAttackingAssassin@CV_AssassinAttacksScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CAttackingAssassin@@QAEXXZ`; this source now defines the PDB member (class model unchanged); same bytes.
namespace NScript { class CPredicateBase; }
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"                              // CCharString (agentNF60: was a local stand-in)

#define FABLE_RETAIL_NSCRIPT
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"

bool __fastcall IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF

#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"                       // : CBaseClass, vtable 0x0129A7D8 (~ slot 0, Validate slot 1)
void operator delete(void* p);                         // 0x00BFE9BC (MSVCR71)
#include "engine/CScriptGameResourceObjectBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"

enum EScriptAIPriority { SCRIPT_AI_PRIORITY_NONE };

// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"

#include "engine/CPredicateBase.h"
namespace NScript {
class CIsThingAlive : public NScript::CPredicateBase { public:                                 // vtable 0x012C32F0: a filter holding a script thing
    CScriptThing m_thing;                              // +0x04
    CIsThingAlive(const CScriptThing& thing) : m_thing(thing) { }
    virtual bool operator()() const;
    virtual CPredicateBase* Clone() const;
    virtual ~CIsThingAlive() { }                                  // 0x00E241B0 (out of line here)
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


extern "C" int __cdecl rand();                         // 0x00BFEB16 (MSVCR71)
// agentNF60: the local CScriptDef model named these members descriptively; engine/CScriptDef.h (Ego_r / FableWin names at the
//   retail offsets) names them: AssassinShoutDistance -> AssassinScreamProximity (+0x3a0).
// agentNF60: AssassinTauntsBegin / End (+0x3ac / +0x3b0) -> AssassinScreamSoundIds (std::vector<CDefString>, +0x3ac) through size() / operator[].
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_OUTOFLINE_GETSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/fable_script_def_global.h"          // pGlobalScriptDef 0x0143E90C (CDefPointer<const CScriptDef>; agentNF60: was a local CScriptDef model and `CScriptDef* pGlobalScriptDef`)
inline CScriptThing::~CScriptThing() { }   // 0x004AA840

namespace NScript {
class CV_AssassinAttacksScript {    // the PDB owner script; only its nested entity class is modelled here
public:
    class CAttackingAssassin;
};
}
using NScript::CV_AssassinAttacksScript;
namespace NScript {
class CV_AssassinAttacksScript::CAttackingAssassin : public CEntityScriptBase {
public:
    void* ParentClass;                                 // +0x14
    void* PMasterData;                                 // +0x18
    bool  HasTaunted;                                  // +0x1c
private:
    virtual void Main();                          // PDB ?Main@CAttackingAssassin@CV_AssassinAttacksScript@NScript@@EAEXXZ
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
// Inline-budget: inline_depth(0) at the end of the predicate's block: Fable.exe calls ~CIsThingAlive there (0x00E241B0). In its object the destructor stood compiled since CTraderToEscort::Main 0x00E20600, too large to be expanded; in this small file it does not.
inline void NScript::CV_AssassinAttacksScript::CAttackingAssassin::Main()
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
    Game->EntitySetThingAsEnemyOfThing(Me, Game->GetHero());
    scripted.FollowThing(Game->GetHero(), 1.0f, true);
    if (!HasTaunted) {
        if (IsActiveThreadTerminating())
            return;
        while (!IsDistanceBetweenThingsUnder(Me, Game->GetHero(), (float)pGlobalScriptDef->AssassinScreamProximity)) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        unsigned long count = pGlobalScriptDef->AssassinScreamSoundIds.size();
        unsigned long index = rand() % count;
        Game->PlaySoundOnThing(Me, pGlobalScriptDef->AssassinScreamSoundIds[index]);
        HasTaunted = true;
        scripted.StopFollowingThing(Game->GetHero());
    }
    do {
        Game->NewScriptFrame();
    } while (!IsActiveThreadTerminating());
}

// Fidelity: scaffolding, not retail. Main is an inline function of its class (FableWin.pdb: a line of a header); this helper makes an object, so that the compiler writes the class table and Main.
namespace {
void* MakeEntity(const NScript::CV_AssassinAttacksScript::CAttackingAssassin& other) { return new NScript::CV_AssassinAttacksScript::CAttackingAssassin(other); }
}
