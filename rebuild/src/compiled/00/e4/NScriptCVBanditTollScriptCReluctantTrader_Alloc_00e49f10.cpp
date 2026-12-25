// NScript::CV_BanditTollScript::CReluctantTrader::Alloc(CV_BanditTollScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script factory of the "ReluctantTrader" binding: new CReluctantTrader(parent, data, me) (CEntityScriptBase(*parent.Game, me), ParentClass = &parent, PMasterData = data) handed to a fresh CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CReluctantTrader@CV_BanditTollScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E49F10, 145 bytes (+ int3 padding), static `__fastcall` (hidden result
//   pointer ecx, parent edx, data and me on the stack), `ret 8`, returns the result pointer.
// Identity: Ego_r.pdb ?Alloc@CReluctantTrader@CV_BanditTollScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z is exactly the symbol this source emits.
//   CV_BanditTollScript::Main 0x00E479B0 (slot 2 of the script vtable 0x012E4B7C, which the "V_BanditToll" script's Alloc stores at its CScriptInfoManager::RegisterScripts registration) stores this address as the factory of the CEntityScriptBinding<CV_BanditTollScript> record named "ReluctantTrader" (site 0x00E47C88).
//   Was landed as _global::Create_CVtable_012e4ef8 (named by the entity vtable address); same shape as the family-pass F014 Alloc rows.
// Callees: scalar operator new 0x00BFEA1A (0x1C = sizeof(CReluctantTrader), then 0x0C for the count block),
//   CScriptThing::CScriptThing(const CScriptThing&) 0x004ABE90 (Me), and the count block's deleter
//   0x00CDEE00 (stored, not called: `if (p) p->~CEntityScriptBase()` deleting, `__fastcall`).
// Data: vtables CEntityScriptBase 0x012C3224 (stored before the Me copy) and CReluctantTrader 0x012E4EF8.
// Layout: Ego_r.pdb CV_BanditTollScript::CReluctantTrader (28 bytes = the retail new size): ParentClass +0x14, PMasterData +0x18.
//   CEntityScriptBase: vptr, Game +0x04, Me +0x08 (Ego_r 20 bytes). The parent's Game is CLevelScriptBase's +0x40.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CV_BANDITTOLLSCRIPT_CRELUCTANTTRADER_CTOR
#define FABLE_RETAIL_CV_BANDITTOLLSCRIPT_CRELUCTANTTRADER_VIRTUALS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CV_BanditTollScript.h"

CCountedPointer<CEntityScriptBase> FABLE_FASTCALL NScript::CV_BanditTollScript::CReluctantTrader::Alloc(CV_BanditTollScript& parent, CScriptDataBase* data, const CScriptThing& me)
{
    return CCountedPointer<CEntityScriptBase>(new CReluctantTrader(parent, data, me));
}
