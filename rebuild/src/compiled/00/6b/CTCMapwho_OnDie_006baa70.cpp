// CCountedPointer<CFaction>::DeleteData(void* data) -- the counted pointer's per-type deleter for CFaction: destroy the faction and free it
// Leaf: ?DeleteData@?$CCountedPointer@VCFaction@@@@SIXPAX@Z
// Retail 0x006BAA70, 23 bytes (+ int3 padding to 32), plain `ret` (static __fastcall: the object in ecx).
// Name: Ego_r.pdb 0x006F6610 and FableWin.pdb 0x024456B0 `?DeleteData@?$CCountedPointer@VCFaction@@@@SIXPAX@Z` (Ego_r: S_GPROC32 in
//   release\faction_manager.obj). Each PDB has only this one name at that address, and no other retail function has these bytes (it is the
//   only body that null-tests, calls ~CFaction 0x006BA6D0 and frees): not an ICF fold of another DeleteData<T>.
//   NFB5 (2026-12-08, acctB_b12b7) respelt the made-up `?OnDie@@YIXPAVCTCMapwho@@@Z` (a local CTCMapwho stand-in) to this name.
// Identity: its two retail references are `mov dword ptr [eax+4], 0x006BAA70` in the CCountedPointer<CFaction>(CFaction*) constructor
//   0x006BAE30 and the same store expanded in the CFactionManager constructor 0x006B97E0 (the count block's DeleteFunc).
// Shape: the shared CCountedPointer<T>::DeleteData body `delete static_cast<T*>(data)` with T = CFaction (engine/CFaction.h: the
//   destructor ~CFaction 0x006BA6D0 is out of line, so it is called, then operator delete 0x00BFE9BC); explicit instantiation of the
//   member alone (the landed 0x00443500 form).
#include "engine/CFaction.h"
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<CFaction>::DeleteData(void*);
