// NScript::CQ_NewOakValeIntroScript::COVI_DeadFather::Main() -- Oakvale intro, the dead father: takes scripting control, teleports to and faces the MK_OVID_DAD marker, loops the CS_DEAD_DAD pose until the quest flags him found, then removes his minimap marker and idles
// Leaf: ?Main@COVI_DeadFather@CQ_NewOakValeIntroScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00DB8300, 529 bytes (+ int3 padding); referenced from the COVI_DeadFather
//   vtable 0x012D9580.
// Callees: the entity-script machinery of the landed CDyingVillager::Main 0x00D7F460 / CHTG_Audience::Main 0x00D72200
//   (CIsThingAlive predicate vtable 0x012C32F0, CScriptThing copy 0x004ABE90 / dtor 0x004AA840, SetPredicate 0x00F35B10,
//   IsActiveThreadTerminating 0x00F35B30, scripted-thing handle 0x0099A380 / IsValid 0x00CD23B9 / Release 0x00CD2770
//   / PlayLoopingAnimation 0x007E73F0 / dtor 0x007E74D0), CCharString 0x0099EBF0 / 0x0099EAE0, CScriptThing::GetAngleXY
//   (vtable slot 10); GameCalls slots 7 NewScriptFrame, 8 StartScriptingEntity, 72 GetThingWithScriptName,
//   352 MiniMapRemoveMarker, 472 EntityTeleportToThing, 474 EntitySetFacingAngle.
// Data: "MK_OVID_DAD" 0x012D95A4 (twice), "CS_DEAD_DAD" 0x012D9598, the animation flag global 0x01375748.
// Layout: Ego_r.pdb COVI_DeadFather (28 bytes): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14,
//   PMasterData +0x18. CQ_NewOakValeIntroScript is retail = Ego_r.pdb - 0x14 (as for the other CQ scripts): DadFound
//   +0x51 (PDB +0x65).
// Shape: the CHTG_Audience::Main skeleton: by-value const char* names build their CCharString temporaries before the
//   pushes; the facing angle is GetThingWithScriptName(...).GetAngleXY() as one argument.
// Naming wave 35: identity reg 00dac119 "OVI_DeadFather" in 00dabac0; Alloc 00db81b0; vtable 012d957c slot 1; PDB ?Main@COVI_DeadFather@CQ_NewOakValeIntroScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified COVI_DeadFather::Main (wave3/labels_alloc.tsv); PDB ?Main@COVI_DeadFather@CQ_NewOakValeIntroScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@COVI_DeadFather@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic); outer stand-in CQ_NewOakValeIntroScript moved into NScript); same bytes. Also: global 0x01375748 respelled NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations.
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
#include "engine/fable_script_animation_defaults.h"
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST = 0, SCRIPT_AI_PRIORITY_LOW = 1, SCRIPT_AI_PRIORITY_MEDIUM = 2, SCRIPT_AI_PRIORITY_HIGH = 3, SCRIPT_AI_PRIORITY_HIGHEST = 4 };
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }

namespace NScript {
class CQ_NewOakValeIntroScript {
public:
 unsigned char _pad[0x51];
 bool DadFound;                                      // +0x51 (PDB +0x65)
public:
    class COVI_DeadFather;           // the entity class below (naming wave 35)
};
}
using NScript::CQ_NewOakValeIntroScript;

namespace NScript {
class CQ_NewOakValeIntroScript::COVI_DeadFather : public CEntityScriptBase {
public:
 virtual CScriptBase* GetParentScript() const;
 CQ_NewOakValeIntroScript* ParentClass;              // +0x14
 void* PMasterData;                                  // +0x18
private:
    virtual void Main();                          // PDB ?Main@COVI_DeadFather@CQ_NewOakValeIntroScript@NScript@@EAEXXZ
};
}
void NScript::CQ_NewOakValeIntroScript::COVI_DeadFather::Main()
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
 Game->EntityTeleportToThing(Me, Game->GetThingWithScriptName("MK_OVID_DAD"), false);
 Game->EntitySetFacingAngle(Me, Game->GetThingWithScriptName("MK_OVID_DAD").GetAngleXY(), true);
 handle.PlayLoopingAnimation("CS_DEAD_DAD", -1, false, true, false, true, NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations, false, false);
 while (!ParentClass->DadFound) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
 }
 if (IsActiveThreadTerminating()) return;
 Game->MiniMapRemoveMarker(Me);
 do {
  Game->NewScriptFrame();
 } while (!IsActiveThreadTerminating());
}
