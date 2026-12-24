// CAbilityButtonGuiDef::CAbilityButtonGuiDef(const CAbilityButtonGuiDef& other) -- copy constructor: the base definition, the class table, then every member
// Leaf: ??0CAbilityButtonGuiDef@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046F1B4, 75 bytes.
// Name: Ego_r.pdb 0x0047C663 and FableWin.pdb 0x01A2C24D. Class table 0x0123610C.
// Class: engine/CAbilityButtonGuiDef.h with the members and the virtual functions of the PDB class record, so the table this unit writes has all 25 slots of Fable.exe.
// The constructor is the compiler's own; a function of this file, never called, makes the compiler write it here.
// Shape: the definition modules are compiled for size; the pragma stands behind the includes, so that inline functions of the headers keep the command line's setting.
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CAbilityButtonGuiDef.h"
#pragma optimize("s", on)

namespace {
// Fidelity: scaffolding, not retail. Never called.
#pragma inline_depth(0)
void ReferenceConstructor(CAbilityButtonGuiDef* object, const CAbilityButtonGuiDef& other) { object->CAbilityButtonGuiDef::CAbilityButtonGuiDef(other); }
#pragma inline_depth()
}
