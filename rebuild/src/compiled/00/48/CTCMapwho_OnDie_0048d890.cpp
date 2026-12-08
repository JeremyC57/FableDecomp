// CCountedPointer<CHeroLogBook>::DeleteData(void* data) -- the counted pointer's per-type deleter for the hero's log book: destroy it and free it
// Leaf: ?DeleteData@?$CCountedPointer@VCHeroLogBook@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0048D890, 23 bytes (+ int3 padding), static __fastcall (the object in ecx), plain `ret`.
// Name (NFB9 2026-12-08, run dd2_hlb; was the made-up `?CTCMapwho_OnDie@@YIXPAVCTCMapwho@@@Z`, shared with 0x00A47040 / 0x00AECBF0): Ego_r.pdb 0x00496A80 and
//   FableWin.pdb 0x01AD5380 ?DeleteData@?$CCountedPointer@VCHeroLogBook@@@@SIXPAX@Z (one name per address in each PDB).
// Identity: its one retail reference is `mov dword ptr [eax+4], 0x0048D890` at 0x0048D900 in Reset 0x0048D8B0 (Ego_r 0x00496AA0 + FableWin 0x01AD35D0
//   ?Reset@?$CCountedPointer@VCHeroLogBook@@@@QAEXPAVCHeroLogBook@@@Z), called by CPlayer::InitPlayerHeroLogBook 0x0048A1A0 (`new` 0x1C = sizeof CHeroLogBook).
//   Ego_r keeps the three in retail's order: ~CHeroLogBook 0x00496A20, DeleteData 0x00496A80, Reset 0x00496AA0 = retail 0x0048D7C0 / 0x0048D890 / 0x0048D8B0.
//   The body calls ~CHeroLogBook 0x0048D7C0 (Ego_r 0x00496A20 + FableWin 0x01AD5F30; its other caller is the ??_G 0x0048D870), then operator delete 0x00BFE9BC.
//   Not an ICF fold: one name per address in each PDB, a call target of its own.
// Shape: the shared CCountedPointer<T>::DeleteData body `delete static_cast<T*>(data)`, explicit instantiation of the member alone (0x00443500 / 0x00AECCA0
//   form), T from engine/CHeroLogBook.h with the add-only FABLE_RETAIL_CHEROLOGBOOK_DTOR_DECL (the destructor out of line, so it is called).
#define FABLE_RETAIL_CHEROLOGBOOK_DTOR_DECL
#include "engine/CHeroLogBook.h"
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<CHeroLogBook>::DeleteData(void*);
