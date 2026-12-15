// NScript::CQ_UndeadRisingScript::CUndeadRisingZombieAttacker::Main() -- conscious filter on Me, take scripting control of the zombie, aim it at the hero, wait for the parent quest to reach state 2, then remove it
// Leaf: ?Main@CUndeadRisingZombieAttacker@CQ_UndeadRisingScript@NScript@@EAEXXZ
// Plan phase 5 (2026-11-05), CScriptThing wave: the local CScriptThing stand-in replaced by the shared engine/CScriptThing.h under FABLE_RETAIL_NSCRIPT (RTTI CScriptThing : CBaseClass, vtable 0x01238C8C, PImp +0x04; ~CScriptThing 0x004AA840 and the copy 0x004ABE90 declared out of line). Also: the engine/CCountedPointer.h include moved up to the header include (the header needs it first).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E0CFF0, length 312 bytes (+ int3 padding). Entity-script slot 1 (Main).
// Callees: CScriptThing(const CScriptThing&) @ 0x004ABE90 / ~CScriptThing @ 0x004AA840 (the CIsThingConscious filter, vtable
// 0x012C2FE8), the filter registration @ 0x00F35B10, IsActiveThreadTerminating @ 0x00F35B30, CBaseIntelligentPointer /
// CBaseObject ctor @ 0x0099A380, the scripted-thing handle's IsValid @ 0x00CD23B9 / Release @ 0x00CD2770 / destructor
// @ 0x007E74D0 (vtable 0x0127094C), CGameScriptInterface slots 7 NewScriptFrame, 8 StartScriptingEntity, 70 GetHero,
// 451 GiveThingBestEnemyTarget (+0x70c), 108 RemoveThing (+0x1b0).
// Layout: the entity-script base {vptr, Game +4, Me +8}, ParentClass +0x14 (the undead-rising quest script, its state at
// +0x5c); CScriptGameResourceObjectScriptedThingBase as the landed CV_ChickenKickingScript ctor 0x00E62830 (16 bytes).
// Shape: the scoped filter object (both vtable stores through ebx), then the handle as a local destroyed out of line on
// every exit after it; `while (!StartScriptingEntity(...)) { frame; if (done) return; }`; the target call reads the
// interface's vtable before GetHero(); the state wait compares against 2 held in ebx.
// Naming wave 35: identity reg 00e0b21e "UndeadRisingZombieAttacker" in 00e0b160; Alloc 00e0cf20; vtable 012dff64 slot 1; PDB ?Main@CUndeadRisingZombieAttacker@CQ_UndeadRisingScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CUndeadRisingZombieAttacker::Main (wave3/labels_alloc.tsv); PDB ?Main@CUndeadRisingZombieAttacker@CQ_UndeadRisingScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CUndeadRisingZombieAttacker@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic); outer stand-in CQ_UndeadRisingScript moved into NScript); same bytes.
namespace NScript { class CPredicateBase; }
#define FABLE_RETAIL_NSCRIPT
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
namespace NScript {
class CPredicateBase
{
public:
    virtual void v00();
};
}
// Naming kit n09: vtable 0x012C2FE8 is NScript::CIsThingConscious's (slot 0 = 0x00CDDAB0 ??RCIsThingConscious@NScript@@UBE_NXZ,
// slot 1 = 0x00CDDAE0 ?Clone@CIsThingConscious@NScript@@..., landed PDB selves; engine/CIsThingConscious.h); the row spelt it CIsThingConscious in the global namespace.
namespace NScript {
class CIsThingConscious : public CPredicateBase { public:                               // vtable 0x012C2FE8: a filter holding a script thing
    CScriptThing m_thing;                                // +0x04
    CIsThingConscious(const CScriptThing& thing) : m_thing(thing) { }
    ~CIsThingConscious() { }
};
}
void operator delete(void* p);                         // 0x00BFE9BC (MSVCR71)
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"                       // : CBaseClass, vtable 0x0129A7D8 (~ slot 0, Validate slot 1)
#include "engine/CScriptGameResourceObjectBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_3 = 3 };
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
namespace NScript {
class CQ_UndeadRisingScript {
public:
    unsigned char _pad00[0x5c];
    long          State;                                 // +0x5c
public:
    class CUndeadRisingZombieAttacker; // the entity class below (naming wave 35)
};
}
using NScript::CQ_UndeadRisingScript;
class CEntityScriptBase
{
    virtual ~CEntityScriptBase();   // retail slot 0 (the stand-in is polymorphic, as retail: the vptr moves here)

public:
    bool IsActiveThreadTerminating() const;   // 0x00F35B30
    void SetPredicate(const NScript::CPredicateBase&);   // 0x00F35B10
};

namespace NScript {
class CQ_UndeadRisingScript::CUndeadRisingZombieAttacker : public CEntityScriptBase {
public:
        CGameScriptInterface*  Game;                         // +0x04
    CScriptThing           Me;                           // +0x08
    CQ_UndeadRisingScript* ParentClass;                  // +0x14
private:
    virtual void Main();                          // PDB ?Main@CUndeadRisingZombieAttacker@CQ_UndeadRisingScript@NScript@@EAEXXZ
};
}

void NScript::CQ_UndeadRisingScript::CUndeadRisingZombieAttacker::Main()
{
    {
        CIsThingConscious filter(Me);
        SetPredicate(filter);
    }
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    CScriptGameResourceObjectScriptedThingBase handle;
    if (handle.IsValid())
        handle.Release();
    while (!Game->StartScriptingEntity(Me, handle, SCRIPT_AI_PRIORITY_3)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->GiveThingBestEnemyTarget(Me, Game->GetHero());
    while (ParentClass->State != 2) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->RemoveThing(Me, true, true);
}