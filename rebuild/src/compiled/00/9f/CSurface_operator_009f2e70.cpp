// CSurface::operator=(const CSurface& other) -- release the current Direct3D surface (Uninitialise, inlined), then share the other surface's COM surface and allocation source, copy the allocated-memory pointer when the source owns one (AllocationSource 2), AddRef the shared surface and return *this
// Leaf: ??4CSurface@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F2E70, length 76 bytes.
// Option S thin row (HP12, 2026-11-29; R496-1, brief item 3): the operator= TU also defines Uninitialise 0x009F2E20 (that row's strong
//   self) and inlines it here, so the body lives in the owner 0x009F2E20's file, included below with no code of its own. Identity:
//   Ego_r.pdb + FableWin.pdb ??4CSurface@@QAEAAV0@ABV0@@Z, engine/CSurface.h FABLE_RETAIL_CSURFACE_ASSIGN (0x009F2E70). Was
//   ??4CSurface_Methods@@QAEAAU0@ABVCSurface@@@Z.
#include "../src/compiled/00/9f/CSurface_Uninitialise_009f2e20.cpp"
