// C2DBoxF::C2DBoxF(const C2DBoxF&) -- copy the four coordinates
// Leaf: ??0C2DBoxF@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041A7C0, 31 bytes, `ret 4`. Both PDBs name it. Its only caller NPlayerGui::GFToScreen 0x00643BEF
// returns a C2DBoxF by value through it.
// Form: the shared header's inline constructor, so this home is the same pick-any COMDAT that its users emit.
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_COPY
#include "engine/C2DBoxF.h"

namespace {   // Fidelity: scaffolding, not retail (the smallest use of the inline constructor, so that this object emits it; never called)
C2DBoxF CopyOfBox(const C2DBoxF& box) { return box; }
}
