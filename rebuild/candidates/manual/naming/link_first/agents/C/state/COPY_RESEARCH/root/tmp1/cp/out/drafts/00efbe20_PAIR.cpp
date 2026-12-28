// NScript::CGuildSealTriggerTestScript::CGuildSealTrigger::Main() -- guild seal trigger: register a conscious filter on Me, then each script frame wait until the hero is within 2 units and, when the hero carries OBJECT_GUILD_SEAL_1, switch this trigger's activation on for ten seconds and off again
// Leaf: ?Main@CGuildSealTrigger@CGuildSealTriggerTestScript@NScript@@EAEXXZ
// Identity (naming wave 11): ?Main@CGuildSealTrigger@CGuildSealTriggerTestScript@NScript@@EAEXXZ (Ego_r.pdb 0x00F79F80, FableWin.pdb
//   0x03AFD280); retail vtable 0x012F6C20 slot 1 is stored by the factory 0x00EFBD40 registered as "GuildSealTrigger". The filter
//   registration 0x00F35B10 is CEntityScriptBase::SetPredicate and IsDone 0x00F35B30 IsActiveThreadTerminating (both PDBs).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00EFBE20, length 337 bytes.
// Callees: CScriptThing(const CScriptThing&) @ 0x004ABE90 into the CIsThingConscious filter (vtable 0x012C2FE8, its
//   destructor @ 0x00EF7AB0 out of line), the filter registration @ 0x00F35B10, IsDone @ 0x00F35B30,
//   IsDistanceBetweenThingsUnder @ 0x00CBE2FF (`__fastcall`), CCharString(const char*, long) @ 0x0099EBF0 /
//   ~CCharString @ 0x0099EAE0 ("OBJECT_GUILD_SEAL_1" @ 0x01251B4C); CScriptThing slot 69 SetActivationTriggerStatus
//   (0x004AB0A0); CGameScriptInterface (vtable 0x01260F0C) slots 7 NewScriptFrame, 70 GetHero, 184
//   IsObjectInThingsPossession, 376 Pause.
// Layout: the entity-script base {vptr, Game +4, CScriptThing Me +8} as the landed CUndeadRisingZombieAttacker::Main
//   0x00E0CFF0 (same filter class) and CHTG_AmbushPoint::Main 0x00D73610.
// Shape: the filter lives in its own `{}` block; the outer `while (!IsActiveThreadTerminating())` is rotated (its test repeated after the
//   bottom NewScriptFrame); the possession result survives the string temporary's destructor in bl.
// Naming wave 35: identity reg 00efbce7 "GuildSealTrigger" in 00efbca0; Alloc 00efbd40; vtable 012f6c20 slot 1; PDB ?Main@CGuildSealTrigger@CGuildSealTriggerTestScript@NScript@@; refs=1; was under-qualified CGuildSealTrigger::Main (wave3/labels_alloc.tsv); PDB ?Main@CGuildSealTrigger@CGuildSealTriggerTestScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was already this symbol, with a bare `// Leaf:` line and the old file name; this source now defines the PDB member (class model unchanged); same bytes.
class CCharString { public:
    void* m_pData;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                                     // 0x0099EAE0
};
class CCPPointerInfo;
#include "engine/CCountedPointer.h"
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
namespace NScript { class CPredicateBase; }
// NScript::CIsThingConscious: the retail model (vtable 0x012C2FE8, Thing +0x04, 0x10); its dtor 0x00EF7AB0 is called out of line.
#include "engine/CIsThingConscious.h"
using NScript::CIsThingConscious;
bool __fastcall IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"

// CEntityScriptBase: the retail model from engine/CEntityScriptBase.h (vtable 0x012C3224, 7 slots, 0x14: Game +0x04, Me +0x08).
#include "engine/CEntityScriptBase.h"
inline CScriptThing::~CScriptThing() { }   // 0x004AA840
namespace NScript {
class CGuildSealTriggerTestScript {        // the PDB owner script (naming wave 11); only its nested entity class is modelled
public:
    class CGuildSealTrigger;
};
class CGuildSealTriggerTestScript::CGuildSealTrigger : public CEntityScriptBase {
private:
    virtual void Main();   // PDB ?Main@<entity>@..@@EAEXXZ: every entity override is private (slot 1)
    virtual void Init();
public:
    virtual CScriptBase* GetParentScript() const;
};
}

inline NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingConscious::~CIsThingConscious() { }
// Fidelity: scaffolding, not retail. In Fable.exe's object an earlier script used the predicate before this one; here this helper does.
namespace {
void* MakePredicate(const CScriptThing& thing) { return new NScript::CIsThingConscious(thing); }
}
// Inline-budget: inline_depth(0) at the end of the predicate's block: Fable.exe calls ~CIsThingConscious there (0x00EF7AB0). In its object the destructor stood compiled since CTraderToEscort::Main 0x00E20600, too large to be expanded; in this small file it does not.
inline void NScript::CGuildSealTriggerTestScript::CGuildSealTrigger::Main()
{
    {
        CIsThingConscious filter(Me);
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
    while (!IsActiveThreadTerminating()) {
        while (!IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 2.0f)) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        if (Game->IsObjectInThingsPossession("OBJECT_GUILD_SEAL_1", Game->GetHero())) {
            if (IsActiveThreadTerminating())
                return;
            Me.SetActivationTriggerStatus(true);
            Game->Pause(10.0f);
            Me.SetActivationTriggerStatus(false);
        }
        Game->NewScriptFrame();
    }
}

// Fidelity: scaffolding, not retail. Main is an inline function of its class (FableWin.pdb: a line of a header); this helper makes an object, so that the compiler writes the class table and Main.
namespace {
void* MakeEntity(const NScript::CGuildSealTriggerTestScript::CGuildSealTrigger& other) { return new NScript::CGuildSealTriggerTestScript::CGuildSealTrigger(other); }
}
