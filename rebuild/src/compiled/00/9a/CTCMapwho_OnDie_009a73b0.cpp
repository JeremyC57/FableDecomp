// CCountedPointer<CProfileManager>::DeleteData(void* data) -- the counted pointer's per-type deleter for the profile manager: destroy it and free it
// Leaf: ?DeleteData@?$CCountedPointer@VCProfileManager@@@@SIXPAX@Z
// Retail 0x009A73B0, 23 bytes (+ int3 padding to 32), plain `ret` (static __fastcall: the object in ecx).
// Name: Ego_r.pdb 0x00AF4B90 and FableWin.pdb 0x02F8E660 `?DeleteData@?$CCountedPointer@VCProfileManager@@@@SIXPAX@Z`.
//   Each PDB has only this one name at that address; the body is the only retail one that null-tests, calls ~CProfileManager 0x009F9020 and
//   frees (0x009F9020's other caller is the scalar deleting destructor 0x009A6BB0): not an ICF fold of another DeleteData<T>.
//   NFB7 (2026-12-08) respelt the made-up `?OnDie@@YIXPAVCTCMapwho@@@Z` (a local CTCMapwho stand-in) to this name.
// Identity: its one retail reference is `mov dword ptr [eax+4], 0x009A73B0` (0x009A7560) in CCountedPointer<CProfileManager>::Reset 0x009A7510
//   (the count block's DeleteFunc), which CSystemManager::Initialise 0x009A6610 calls with `new CProfileManager` (0x78 bytes, ctor 0x009F9160)
//   for its ProfileManager member +0xF8. 0x009F9020 = ??1CProfileManager@@QAE@XZ (Ego_r.pdb 0x00B4C2B0 / FableWin.pdb 0x030C0370): it destroys
//   the retail members at +0x68 / +0x50 / +0x5C / +0x4C, Ego_r.pdb CProfileManager's ProfileTree / IDToProfileName / ProfileNameToID /
//   ProfileList at their STLport offsets (list 4 bytes, map 12; ProfileList +0x4C as in Ego_r; sizeof 0x78 = the `new`).
// Shape: the shared CCountedPointer<T>::DeleteData body `delete static_cast<T*>(data)`; CProfileManager has no shared header (the landed
//   0x009A6610 declares it locally too), so the class is declared here with only its out-of-line destructor; then operator delete 0x00BFE9BC.
//   Explicit instantiation of the member alone (the landed 0x00443500 / 0x006BAA70 form).
#include "engine/CCountedPointer.h"

class CProfileManager {
public:
    ~CProfileManager();                       // 0x009F9020 (Ego_r.pdb ??1CProfileManager@@QAE@XZ)
};

template void FABLE_FASTCALL CCountedPointer<CProfileManager>::DeleteData(void*);
