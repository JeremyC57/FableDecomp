// CScreenFilterSThingByPass::`scalar deleting destructor'(unsigned int)
// Leaf: ??_GCScreenFilterSThingByPass@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CD2CCC, thiscall, `ret 4`; size-optimised unit; nothing in Fable.exe refers to it.
// Name: FableWin.pdb and Ego_d.pdb. Callee: CScriptThing::~CScriptThing 0x004AA840 on the only member with a destructor (+0).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScreenFilterSThingByPass.h"
#pragma optimize("s", on)
namespace {
// Fidelity: scaffolding, not retail: makes the compiler emit the deleting destructor.
void DeleteObject(CScreenFilterSThingByPass* object) { delete object; }
}
