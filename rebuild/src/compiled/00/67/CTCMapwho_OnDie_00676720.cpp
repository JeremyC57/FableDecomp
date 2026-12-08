// CCountedPointer<CRandomAppearanceMorph>::DeleteData(void* data) -- the counted pointer's per-type deleter for a random-appearance morph table: destroy it and free it
// Leaf: ?DeleteData@?$CCountedPointer@VCRandomAppearanceMorph@@@@SIXPAX@Z
// Retail 0x00676720, static __fastcall (the object in ecx), plain `ret`.
// Name: Ego_r.pdb 0x006A7C20 and FableWin.pdb 0x01FBEB40 `?DeleteData@?$CCountedPointer@VCRandomAppearanceMorph@@@@SIXPAX@Z` (one name per
//   address in each PDB; the body calls ~CRandomAppearanceMorph 0x00675B10, whose only other caller is its ??_G: not an ICF fold).
//   NFB7 (2026-12-08, run ondie) respelt the made-up `?OnDie@@YIXPAVCTCMapwho@@@Z` (a local CTCMapwho stand-in) to this name.
// Identity: its one retail reference is `mov dword ptr [eax+4], 0x00676720` in Reset 0x00676840 (the count block's DeleteFunc), called by the
//   CCreatureDef ctor 0x006765A0 for member +0xFC (Ego_r CCreatureDef::PRandomAppearanceMorph, a CCountedPointer<CRandomAppearanceMorph>).
// Shape: the shared CCountedPointer<T>::DeleteData body `delete static_cast<T*>(data)`; FABLE_RETAIL_CRANDOMAPPEARANCEMORPH_DTOR_DECL declares
//   the destructor out of line so it is called, then operator delete 0x00BFE9BC; explicit instantiation of the member alone (0x00443500 form).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRANDOMAPPEARANCEMORPH_DTOR_DECL
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
#include "engine/CRandomAppearanceMorph.h"

template void FABLE_FASTCALL CCountedPointer<CRandomAppearanceMorph>::DeleteData(void*);
