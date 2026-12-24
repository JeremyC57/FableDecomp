// CEnvironmentThemeDef::CEnvironmentThemeDef(const CEnvironmentThemeDef& other) -- copy constructor: the base definition, the class table, then every member
// Leaf: ??0CEnvironmentThemeDef@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0047318D, 333 bytes.
// Name: Ego_r.pdb 0x0047C6F5 and FableWin.pdb 0x01A2C3AF. Class table 0x01236244.
// Class: engine/CEnvironmentThemeDef.h with the members and the virtual functions of the PDB class record, so the table this unit writes has all 25 slots of Fable.exe.
// The constructor is the compiler's own; a function of this file, never called, makes the compiler write it here.
// Shape: the definition modules are compiled for size; the pragma stands behind the includes, so that inline functions of the headers keep the command line's setting.
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CEnvironmentThemeDef.h"
#pragma optimize("s", on)

namespace {
// Fidelity: scaffolding, not retail. Never called.
#pragma inline_depth(0)
void ReferenceConstructor(CEnvironmentThemeDef* object, const CEnvironmentThemeDef& other) { object->CEnvironmentThemeDef::CEnvironmentThemeDef(other); }
#pragma inline_depth()
}
