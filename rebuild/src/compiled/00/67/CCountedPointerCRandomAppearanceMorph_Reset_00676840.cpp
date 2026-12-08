// CCountedPointer<CRandomAppearanceMorph>::Reset(CRandomAppearanceMorph* data) -- drop the current share (destroying the morph table on the last reference), then adopt data with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@VCRandomAppearanceMorph@@@@QAEXPAVCRandomAppearanceMorph@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00676840, 103 bytes, thiscall, `ret 4`. Stores DeleteData 0x00676720.
// Names (NFB7 2026-12-08, run ondie; was the stand-in CCountedPointer_00676720::Reset with a local count-block model): Ego_r.pdb 0x006A86C0 and
//   FableWin.pdb 0x01FBDAB0 ?Reset@?$CCountedPointer@VCRandomAppearanceMorph@@@@QAEXPAVCRandomAppearanceMorph@@@Z, the spelling its caller the
//   CCreatureDef ctor 0x006765A0 already binds; the body stores CCountedPointer<CRandomAppearanceMorph>::DeleteData 0x00676720 (Ego_r 0x006A7C20 +
//   FableWin 0x01FBEB40) as the count block's DeleteFunc.
// Shape: engine/CCountedPointer.h Reset (the 0x0069C3D0 / 0x009A7510 recipe): ReleaseData expanded, Data = data, then the count block for a
//   non-null data re-reads Data through `this`; a failed new leaves Info 0. The DeleteData COMDAT this TU instantiates is 0x00676720's body
//   (FABLE_RETAIL_CRANDOMAPPEARANCEMORPH_DTOR_DECL: the destructor 0x00675B10 called out of line).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRANDOMAPPEARANCEMORPH_DTOR_DECL
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
#include "engine/CRandomAppearanceMorph.h"

template void CCountedPointer<CRandomAppearanceMorph>::Reset(CRandomAppearanceMorph*);
