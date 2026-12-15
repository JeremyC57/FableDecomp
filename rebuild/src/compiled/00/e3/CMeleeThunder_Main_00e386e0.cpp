// NScript::CV_AssassinAttacksScript::CChestHidingAssassin::Main() (0x00E386E0) -- conscious filter on Me; the first time, take scripted control (priority 4) and play
// Revisit: inline-depth -- byte-exact, but reached with #pragma inline_depth regions retail most likely never wrote; redo pragma-free once the retail mechanism is found (owner 2026-11-02; docs/pipeline/INLINE_DEPTH_REVISIT.md).
//   the jump-from-chest combat animation to its end; then take scripted control (priority 3), make Me the hero's enemy,
//   follow the hero and idle until the script is done
// Leaf: ?Main@CChestHidingAssassin@CV_AssassinAttacksScript@NScript@@EAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Identity (naming wave 11): ?Main@CChestHidingAssassin@CV_AssassinAttacksScript@NScript@@EAEXXZ (Ego_r.pdb / FableWin.pdb name lists); retail vtable 0x012E3704 slot 1 is stored by the factory 0x00E385D0 registered as "ChestHidingAssassin"
// Retail: Fable.exe @ 0x00E386E0, 523 bytes (+ int3 padding), plain `ret`.
// Callees: CIsThingConscious filter (vtable 0x012C2FE8, CScriptThing copy 0x004ABE90, out-of-line ~CScriptThing
//   0x004AA840), SetPredicate 0x00F35B10, IsActiveThreadTerminating 0x00F35B30, CBaseObject ctor 0x0099A380, the
//   scripted-thing handle's IsValid 0x00CD23B9 / Release 0x00CD2770 / PlayCombatAnimation 0x007E73E0 /
//   IsPerformingScriptTask 0x007E7450 / FollowThing 0x007E7320 / destructor 0x007E74D0; GameCalls slots 7
//   NewScriptFrame, 8 StartScriptingEntity, 70 GetHero, 597 EntitySetThingAsEnemyOfThing. String "SCRIPT_JUMP_FROM_CHEST"
//   0x012E3720.
// Layout: CEntityScriptBase {vptr, Game +4, Me +8} + ParentClass +0x14, PMasterData +0x18, a "jumped" flag +0x1c; the
//   scripted-thing handle is the landed CAttackingAssassin::Main 0x00E383A0 model.
#include "fable_compiler.h"
namespace NScript { class CPredicateBase; }
#include "engine/C3DVector.h"
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                                    // 0x0099EAE0
};
void operator delete(void* p);                          // 0x00BFE9BC (MSVCR71)
int __cdecl rand();                                     // 0x00BFEB16
#include "engine/CCountedPointer.h"
struct CScriptThingImpl;
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (the row's local CBase)
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
// Retail expands these at this row's sites (the local model had them in class): defined inline after the header.
inline CScriptThing::CScriptThing() {}
FABLE_FORCEINLINE CScriptThing::~CScriptThing() {}
inline CScriptThing& CScriptThing::operator=(const CScriptThing& other) { PImp = other.PImp; return *this; }
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"                       // : CBaseClass, vtable 0x0129A7D8 (~ slot 0, Validate slot 1)
struct CCountedPointerWords {
    void* Data;
    void* Info;
    CCountedPointerWords() : Data(0), Info(0) { }
};
#include "engine/CScriptGameResourceObjectBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_NONE };
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
namespace NScript {
class __declspec(novtable) CPredicateBase
{
public:
    virtual void f00();
};
}
#pragma inline_depth(0)
// Naming kit n09: vtable 0x012C2FE8 is NScript::CIsThingConscious's (slot 0 = 0x00CDDAB0 ??RCIsThingConscious@NScript@@UBE_NXZ,
// slot 1 = 0x00CDDAE0 ?Clone@CIsThingConscious@NScript@@..., landed PDB selves; engine/CIsThingConscious.h); the row spelt it CIsThingConscious in the global namespace.
namespace NScript {
class CIsThingConscious : public CPredicateBase { public:                              // vtable 0x012C2FE8: a filter holding a script thing
    CScriptThing m_thing;                               // +0x04
    CIsThingConscious(const CScriptThing& thing) : m_thing(thing) { }
    ~CIsThingConscious() { }
};
}
#pragma inline_depth()
// CEntityScriptBase: the retail model from engine/CEntityScriptBase.h (vtable 0x012C3224, 7 slots, 0x14: Game +0x04, Me +0x08).
#include "engine/CEntityScriptBase.h"
namespace NScript {
class CV_AssassinAttacksScript {                // the PDB owner script (naming wave 11); only its nested entity class is modelled
public:
    class CChestHidingAssassin;                        // the entity class below (naming wave 11)
};
}
using NScript::CV_AssassinAttacksScript;
namespace NScript {
class CV_AssassinAttacksScript::CChestHidingAssassin : public CEntityScriptBase {
public:
    void* ParentClass;                                  // +0x14
    void* PMasterData;                                  // +0x18
    bool  HasJumped;                                    // +0x1c
private:
    virtual void Main();   // PDB ?Main@<entity>@..@@EAEXXZ: every entity override is private (slot 1)
public:
};
}

void NScript::CV_AssassinAttacksScript::CChestHidingAssassin::Main()
{
    SetPredicate(CIsThingConscious(Me));
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    CScriptGameResourceObjectScriptedThingBase scripted;
    if (!HasJumped) {
        if (IsActiveThreadTerminating())
            return;
        HasJumped = true;
        if (scripted.IsValid())
            scripted.Release();
        while (!Game->StartScriptingEntity(Me, scripted, (EScriptAIPriority)4)) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        scripted.PlayCombatAnimation("SCRIPT_JUMP_FROM_CHEST", true, false, false, true, false, false);
        while (scripted.IsPerformingScriptTask()) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
    }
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
    do {
        Game->NewScriptFrame();
    } while (!IsActiveThreadTerminating());
}
