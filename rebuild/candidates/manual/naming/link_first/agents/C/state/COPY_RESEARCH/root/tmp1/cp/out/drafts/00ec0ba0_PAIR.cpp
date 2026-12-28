// NScript::CV_ParanoidWhispersScript::CSecretWhisperingFriend::Main() -- the secret whispering man: look up "SecretWhisperingMan", take Me under scripted control, remove Me if the soul-mother quest is active, then while the quest stage (parent +0x48) is 5 give Me the hero as best enemy target, and while it is 1 walk Me back to its stored position and face the "M_SecretWhisperLookAtPos" marker
// Leaf: ?Main@CSecretWhisperingFriend@CV_ParanoidWhispersScript@NScript@@EAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Inline-split: exits wrapped individually; retail's construct is unproven
// Identity (naming wave 11): ?Main@CSecretWhisperingFriend@CV_ParanoidWhispersScript@NScript@@EAEXXZ (Ego_r.pdb / FableWin.pdb name lists); retail vtable 0x012F11F8 slot 1 is stored by the factory 0x00EC0A50 registered as "SecretWhisperingFriend"
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EC0BA0, 1114 bytes (+ int3 padding), plain `ret`; entity-script vtable slot 1 (Main).
// Literals "SecretWhisperingMan" 0x012F0FD0, "Q_HeroSoulsMother" 0x012D3210, "M_SecretWhisperLookAtPos" 0x012F11C0.
// Callees: CScriptThing copy 0x004ABE90 / ~CScriptThing 0x004AA840, ~CIsThingAlive 0x00E241B0, RegisterFilter 0x00F35B10,
//   IsActiveThreadTerminating 0x00F35B30, CBaseIntelligentPointer ctor 0x0099A380, handle IsValid 0x00CD23B9 /
//   Release 0x00CD2770 / MoveToPosition 0x007E72F0 / ClearCommands 0x007E7360 / IsPerformingScriptTask 0x007E7450 /
//   dtor 0x007E74D0, IsDistanceFromThingToPositionOver 0x00CBE45C (__fastcall); GameCalls slots 7, 8, 70, 72, 108, 284, 451, 475;
//   CScriptThing slots 6 GetPos, 7 GetHomePos (results unused).
// Layout: CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14 (quest stage +0x48), home position C3DVector +0x1c.
// Naming wave 35: identity reg 00ebf030 "SecretWhisperingFriend" in 00ebef80; Alloc 00ec0a50; vtable 012f11f8 slot 1; PDB ?Main@CSecretWhisperingFriend@CV_ParanoidWhispersScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CSecretWhisperingFriend::Main (wave3/labels_alloc.tsv); PDB ?Main@CSecretWhisperingFriend@CV_ParanoidWhispersScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was already this symbol, with a bare `// Leaf:` line and the old file name; this source now defines the PDB member (class model unchanged); same bytes.
namespace NScript { class CPredicateBase; }
#include "engine/C3DVector.h"
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                                    // 0x0099EAE0
};
void operator delete(void* p);                          // 0x00BFE9BC (MSVCR71)
#include "engine/CCountedPointer.h"
struct CScriptThingImpl;
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
// Retail expands these at this row's sites (the local model had them in class): defined inline after the header.
inline CScriptThing::~CScriptThing() { }
// NScript predicates: the retail models from the shared headers (CPredicateBase: operator() / Clone / ~ slots 0-2; CIsThingAlive: CScriptThing Thing +0x04, 0x10).
#include "engine/CIsThingAlive.h"
// Retail expands these at this row's sites (the local model had them in class): defined inline after the header.
namespace NScript {
}
namespace NScript {
}
using NScript::CIsThingAlive;
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_NONE };
enum EScriptEntityMoveType { SCRIPT_MOVE_DEFAULT };
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"                       // : CBaseClass, vtable 0x0129A7D8 (~ slot 0, Validate slot 1)
#include "engine/fable_slot_types.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"

// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
bool __fastcall IsDistanceFromThingToPositionOver(const CScriptThing& thing, const C3DVector& pos, float distance);   // 0x00CBE45C
namespace NScript {
class CV_ParanoidWhispersScript {
public:
    unsigned char _pad00[0x48];
    long Stage;                                         // +0x48
public:
    class CSecretWhisperingFriend;                        // the entity class below (naming wave 11)
};
}
using NScript::CV_ParanoidWhispersScript;
// CEntityScriptBase: the retail model from engine/CEntityScriptBase.h (vtable 0x012C3224, 7 slots, 0x14: Game +0x04, Me +0x08).
#include "engine/CEntityScriptBase.h"
namespace NScript {
class CV_ParanoidWhispersScript::CSecretWhisperingFriend : public CEntityScriptBase {
public:
    CV_ParanoidWhispersScript* ParentClass;                          // +0x14
    void*         PMasterData;                          // +0x18
    C3DVector     HomePosition;                         // +0x1c
private:
    virtual void Main();   // PDB ?Main@<entity>@..@@EAEXXZ: every entity override is private (slot 1)
    virtual void Init();
    virtual void OnPredicateFail();
public:
    virtual CScriptBase* GetParentScript() const;
public:
};
}

inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
// Fidelity: scaffolding, not retail. In Fable.exe's object other scripts used the handle before this Main; here this helper does.
namespace {
void UseScriptedThingHandle() { CScriptGameResourceObjectScriptedThingBase handle; }
}
// Fidelity: scaffolding, not retail. In Fable.exe's object an earlier script used the predicate before this one; here this helper does.
namespace {
void* MakePredicate(const CScriptThing& thing) { return new NScript::CIsThingAlive(thing); }
}
// Inline-budget: inline_depth(0) at the end of the predicate's block: Fable.exe calls ~CIsThingAlive there (0x00E241B0). In its object the destructor stood compiled since CTraderToEscort::Main 0x00E20600, too large to be expanded; in this small file it does not.
inline void NScript::CV_ParanoidWhispersScript::CSecretWhisperingFriend::Main()
{
    CScriptThing man = Game->GetThingWithScriptName("SecretWhisperingMan");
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
    do { if (IsActiveThreadTerminating()) return; } while (0);
    CScriptGameResourceObjectScriptedThingBase scripted;
    if (scripted.IsValid())
        scripted.Release();
    while (!Game->StartScriptingEntity(Me, scripted, (EScriptAIPriority)4)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    if (Game->IsQuestActive("Q_HeroSoulsMother")) {
        if (IsActiveThreadTerminating())
            return;
        Game->RemoveThing(Me, false, false);
    }
    if (IsActiveThreadTerminating())
        return;
    do {
        if (ParentClass->Stage == 5) {
            if (IsActiveThreadTerminating())
                return;
            Game->GiveThingBestEnemyTarget(Me, Game->GetHero());
            if (scripted.IsValid())
                scripted.Release();
            while (ParentClass->Stage == 5) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
            }
            if (IsActiveThreadTerminating())
                return;
            if (scripted.IsValid())
                scripted.Release();
            while (!Game->StartScriptingEntity(Me, scripted, (EScriptAIPriority)4)) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
            }
            if (IsActiveThreadTerminating())
                return;
        }
        do { if (IsActiveThreadTerminating()) return; } while (0);
        while (ParentClass->Stage == 1) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
            Me.GetHomePos();
            Me.GetPos();
            while (IsDistanceFromThingToPositionOver(Me, HomePosition, 0.5f) && ParentClass->Stage == 1) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
                if (!scripted.IsPerformingScriptTask()) {
                    if (IsActiveThreadTerminating())
                        return;
                    scripted.MoveToPosition(HomePosition, 0.0f, (EScriptEntityMoveType)0, false, false);
                }
            }
            if (IsActiveThreadTerminating())
                return;
            if (ParentClass->Stage != 5) {
                if (IsActiveThreadTerminating())
                    return;
                scripted.ClearCommands();
                Game->EntitySetFacingAngleTowardsThing(Me, Game->GetThingWithScriptName("M_SecretWhisperLookAtPos"), false);
                while (ParentClass->Stage == 1) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating())
                        return;
                }
                if (IsActiveThreadTerminating())
                    return;
            }
        }
        if (IsActiveThreadTerminating())
            return;
        Game->NewScriptFrame();
    } while (!IsActiveThreadTerminating());
}

// Fidelity: scaffolding, not retail. Main is an inline function of its class (FableWin.pdb: a line of a header); this helper makes an object, so that the compiler writes the class table and Main.
namespace {
void* MakeEntity(const NScript::CV_ParanoidWhispersScript::CSecretWhisperingFriend& other) { return new NScript::CV_ParanoidWhispersScript::CSecretWhisperingFriend(other); }
}
