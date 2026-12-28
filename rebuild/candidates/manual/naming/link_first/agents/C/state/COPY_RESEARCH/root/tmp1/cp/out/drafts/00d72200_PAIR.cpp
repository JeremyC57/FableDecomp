// NScript::CQ_HangingTreeGoodScript::CHTG_Audience::Main() -- Hanging Tree (good) audience member: takes scripting control, looks up the chop-block watch point, the executioner and the prisoner, allies itself with the executioner, waits until the hero (15), the prisoner (10) or the quest's tracked thing (10) comes near, then makes the executioner an evil and the hero a good opinion source, releases control and idles
// Leaf: ?Main@CHTG_Audience@CQ_HangingTreeGoodScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D72200, length 720 bytes (+ int3 padding).
// Callees: the entity-script machinery of the landed CDyingVillager::Main 0x00D7F460 (CIsThingAlive predicate vtable
//   0x012C32F0, CScriptThing copy 0x004ABE90 / dtor 0x004AA840 / operator= 0x008AB980, SetPredicate 0x00F35B10,
//   IsActiveThreadTerminating 0x00F35B30, the scripted-thing handle: CBaseObject ctor 0x0099A380, IsValid 0x00CD23B9,
//   Release 0x00CD2770, dtor 0x007E74D0), IsDistanceBetweenThingsUnder 0x00CBE2FF (__fastcall), CCharString 0x0099EBF0 /
//   0x0099EAE0; GameCalls slots 7 NewScriptFrame, 8 StartScriptingEntity, 70 GetHero, 72 GetThingWithScriptName,
//   599 EntitySetThingAsAllyOfThing, 622 EntitySetAsOpinionSource.
// Data: "HTG_Executioner" 0x012D2698, "HTG_AudienceWatchPoint" 0x012D27F0, "HTG_Prisoner" 0x012D270C,
//   "OPINION_SOURCE_INANIMATE_EVIL_HIGH" 0x012CB260, "OPINION_SOURCE_INANIMATE_GOOD_HIGH" 0x012D2948.
// Layout: Ego_r.pdb CHTG_Audience (64 bytes): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14 (its tracked
//   script thing at +0x68, as in the landed CHTG_AmbushPoint::Main 0x00D73610), PMasterData +0x18, ChopBlockMarker +0x1c,
//   ExecutionerGuy +0x28, PrisonerGuy +0x34.
// Naming wave 35: identity reg 00d6f856 "HTG_Audience" in 00d6f4b0; Alloc 00d720e0; vtable 012d292c slot 1; PDB ?Main@CHTG_Audience@CQ_HangingTreeGoodScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CHTG_Audience::Main (wave3/labels_alloc.tsv); PDB ?Main@CHTG_Audience@CQ_HangingTreeGoodScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CHTG_Audience@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic); outer stand-in CQ_HangingTreeGoodScript moved into NScript); same bytes. Also: global 0x01375748 respelled NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations.
// Model: shared headers only (CScriptThing, CEntityScriptBase, CGameScriptInterfaceBase, the CBaseObject-family handle with its implicit
//   destructor, CIsThingAlive). The implicit handle destructor makes the class table's ??_G 0x007E7520 and ~ 0x007E74D0 the home's bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
class CScriptThing;
template <> CCountedPointer<CScriptThing>& CCountedPointer<CScriptThing>::operator=(const CCountedPointer<CScriptThing>&);   // 0x00704580
#include "engine/CScriptThing.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/C3DVector.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST = 0, SCRIPT_AI_PRIORITY_LOW = 1, SCRIPT_AI_PRIORITY_MEDIUM = 2, SCRIPT_AI_PRIORITY_HIGH = 3, SCRIPT_AI_PRIORITY_HIGHEST = 4 };
bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }

namespace NScript {
class CQ_HangingTreeGoodScript {
public:
 unsigned char _pad[0x68];
 CScriptThing  TrackedThing;                         // +0x68
public:
    class CHTG_Audience;             // the entity class below (naming wave 35)
};
}
using NScript::CQ_HangingTreeGoodScript;

namespace NScript {
class CQ_HangingTreeGoodScript::CHTG_Audience : public CEntityScriptBase {
public:
 virtual CScriptBase* GetParentScript() const;
 CQ_HangingTreeGoodScript* ParentClass;              // +0x14
 void* PMasterData;                                  // +0x18
 CScriptThing ChopBlockMarker;                       // +0x1c
 CScriptThing ExecutionerGuy;                        // +0x28
 CScriptThing PrisonerGuy;                           // +0x34
private:
    virtual void Main();                          // PDB ?Main@CHTG_Audience@CQ_HangingTreeGoodScript@NScript@@EAEXXZ
};
}
void NScript::CQ_HangingTreeGoodScript::CHTG_Audience::Main()
{
 SetPredicate(NScript::CIsThingAlive(Me));
 Game->NewScriptFrame();
 if (IsActiveThreadTerminating()) return;
 CScriptGameResourceObjectScriptedThingBase handle;
 if (handle.IsValid())
  handle.Release();
 while (!Game->StartScriptingEntity(Me, handle, SCRIPT_AI_PRIORITY_HIGHEST)) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
 }
 if (IsActiveThreadTerminating()) return;
 ExecutionerGuy = Game->GetThingWithScriptName("HTG_Executioner");
 ChopBlockMarker = Game->GetThingWithScriptName("HTG_AudienceWatchPoint");
 PrisonerGuy = Game->GetThingWithScriptName("HTG_Prisoner");
 Game->EntitySetThingAsAllyOfThing(Me, ExecutionerGuy);
 while (!IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 15.0f)
        && !IsDistanceBetweenThingsUnder(Me, PrisonerGuy, 10.0f)
        && !IsDistanceBetweenThingsUnder(Me, ParentClass->TrackedThing, 10.0f)) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
 }
 if (IsActiveThreadTerminating()) return;
 Game->EntitySetAsOpinionSource(ExecutionerGuy, "OPINION_SOURCE_INANIMATE_EVIL_HIGH");
 Game->EntitySetAsOpinionSource(Game->GetHero(), "OPINION_SOURCE_INANIMATE_GOOD_HIGH");
 if (handle.IsValid())
  handle.Release();
 do {
  Game->NewScriptFrame();
 } while (!IsActiveThreadTerminating());
}
