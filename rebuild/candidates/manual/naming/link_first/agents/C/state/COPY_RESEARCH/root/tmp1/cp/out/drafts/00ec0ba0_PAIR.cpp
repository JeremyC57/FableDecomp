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
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CV_ParanoidWhispersScript.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CIsThingAlive.h"
inline CScriptThing::~CScriptThing() { }   // 0x004AA840
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_NONE };
enum EScriptEntityMoveType { SCRIPT_MOVE_DEFAULT };
bool FABLE_FASTCALL IsDistanceFromThingToPositionOver(const CScriptThing& thing, const C3DVector& pos, float distance);   // 0x00CBE45C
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
        if (ParentClass.ParanoidState == 5) {
            if (IsActiveThreadTerminating())
                return;
            Game->GiveThingBestEnemyTarget(Me, Game->GetHero());
            if (scripted.IsValid())
                scripted.Release();
            while (ParentClass.ParanoidState == 5) {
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
        while (ParentClass.ParanoidState == 1) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
            Me.GetHomePos();
            Me.GetPos();
            while (IsDistanceFromThingToPositionOver(Me, StartPos, 0.5f) && ParentClass.ParanoidState == 1) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
                if (!scripted.IsPerformingScriptTask()) {
                    if (IsActiveThreadTerminating())
                        return;
                    scripted.MoveToPosition(StartPos, 0.0f, (EScriptEntityMoveType)0, false, false);
                }
            }
            if (IsActiveThreadTerminating())
                return;
            if (ParentClass.ParanoidState != 5) {
                if (IsActiveThreadTerminating())
                    return;
                scripted.ClearCommands();
                Game->EntitySetFacingAngleTowardsThing(Me, Game->GetThingWithScriptName("M_SecretWhisperLookAtPos"), false);
                while (ParentClass.ParanoidState == 1) {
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

void* __cdecl operator new(unsigned int size);
// The constructor and Alloc 0x00EC0A50 are inline as FableWin.pdb has them; Alloc stores the class table, and with it Main is written.
inline NScript::CV_ParanoidWhispersScript::CSecretWhisperingFriend::CSecretWhisperingFriend(CV_ParanoidWhispersScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(*parent.Game, me), ParentClass(parent)
{
    PMasterData = (CQ_SunnyvaleMasterData*)data;
}
inline CCountedPointer<CEntityScriptBase> FABLE_FASTCALL NScript::CV_ParanoidWhispersScript::CSecretWhisperingFriend::Alloc(CV_ParanoidWhispersScript& parent, CScriptDataBase* data, const CScriptThing& me)
{
    return CCountedPointer<CEntityScriptBase>(new CSecretWhisperingFriend(parent, data, me));
}

// Fidelity: scaffolding, not retail. In retail the script's RegisterMain takes the address of Alloc; here this helper does.
namespace {
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *EntityFactory)(NScript::CV_ParanoidWhispersScript&, CScriptDataBase*, const CScriptThing&);
EntityFactory ReferenceEntity() { return &NScript::CV_ParanoidWhispersScript::CSecretWhisperingFriend::Alloc; }
}
