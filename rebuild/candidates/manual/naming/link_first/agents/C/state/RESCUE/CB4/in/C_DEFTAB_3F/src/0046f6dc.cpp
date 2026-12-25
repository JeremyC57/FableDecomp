// CLensFlareElementDef::CLensFlareElementDef(const CLensFlareElementDef& other) -- copy constructor: the base definition, the class table, then every member
// Leaf: ??0CLensFlareElementDef@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046F6DC, 71 bytes.
// Name: Ego_r.pdb 0x0047C6AE and FableWin.pdb 0x01A2C311. Class table 0x01236174.
// Class: engine/CLensFlareElementDef.h with the members and the virtual functions of the PDB class record, so the table this unit writes has all 25 slots of Fable.exe.
// The constructor is the compiler's own; a function of this file, never called, makes the compiler write it here.
// Shape: the definition modules are compiled for size; the pragma stands behind the includes, so that inline functions of the headers keep the command line's setting.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CRGBCOLOUR_CURSOR_COPY_INLINE_PASS22
#include "engine/CLensFlareElementDef.h"
#pragma optimize("s", on)

namespace {
// Fidelity: scaffolding, not retail. Never called.
void ReferenceConstructor(CLensFlareElementDef* object, const CLensFlareElementDef& other) { object->CLensFlareElementDef::CLensFlareElementDef(other); }
}
