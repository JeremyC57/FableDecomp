// NScript::CQ_WaspBossScript::CHornetDrone::Alloc(CQ_WaspBossScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script factory of the "HornetDrone" binding: new CHornetDrone(parent, data, me) (CEntityScriptBase(*parent.Game, me), ParentClass = &parent, PMasterData = data) handed to a fresh CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CHornetDrone@CQ_WaspBossScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E11CD0, 145 bytes (+ int3 padding), static `__fastcall` (hidden result
//   pointer ecx, parent edx, data and me on the stack), `ret 8`, returns the result pointer.
// Identity: Ego_r.pdb ?Alloc@CHornetDrone@CQ_WaspBossScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z is exactly the symbol this source emits.
//   CQ_WaspBossScript::Main 0x00E0EA40 (slot 2 of the script vtable 0x012E00E4, which the "Q_WaspBoss" script's Alloc stores at its CScriptInfoManager::RegisterScripts registration) stores this address as the factory of the CEntityScriptBinding<CQ_WaspBossScript> record named "HornetDrone" (site 0x00E0EE8A).
//   Was landed as _global::Create_CVtable_012e0518 (named by the entity vtable address); same shape as the family-pass F014 Alloc rows.
// Callees: scalar operator new 0x00BFEA1A (0x20 = sizeof(CHornetDrone), then 0x0C for the count block),
//   CScriptThing::CScriptThing(const CScriptThing&) 0x004ABE90 (Me), and the count block's deleter
//   0x00CDEE00 (stored, not called: `if (p) p->~CEntityScriptBase()` deleting, `__fastcall`).
// Data: vtables CEntityScriptBase 0x012C3224 (stored before the Me copy) and CHornetDrone 0x012E0518.
// Layout: Ego_r.pdb CQ_WaspBossScript::CHornetDrone (32 bytes = the retail new size): ParentClass +0x14, PMasterData +0x18, EatNow +0x1C.
//   CEntityScriptBase: vptr, Game +0x04, Me +0x08 (Ego_r 20 bytes). The parent's Game is CLevelScriptBase's +0x40.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_WASPBOSSSCRIPT_HORNETDRONE
#define FABLE_RETAIL_CQ_WASPBOSSSCRIPT_HORNETDRONE_CTOR
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/NScript_CQ_WaspBossScript.h"

CCountedPointer<CEntityScriptBase> FABLE_FASTCALL NScript::CQ_WaspBossScript::CHornetDrone::Alloc(CQ_WaspBossScript& parent, CScriptDataBase* data, const CScriptThing& me)
{
    return CCountedPointer<CEntityScriptBase>(new CHornetDrone(parent, data, me));
}
