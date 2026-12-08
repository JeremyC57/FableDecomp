// CCountedPointer<CProfileManager>::Reset(CProfileManager* data) -- drop the current share (destroying the profile manager on the last reference), then adopt data with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@VCProfileManager@@@@QAEXPAVCProfileManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009A7510, 103 bytes, thiscall, `ret 4`. Stores DeleteData 0x009A73B0.
// Names (NFB7 2026-12-08; was the stand-in CCountedPointer_009a73b0::Reset with a local count-block model): Ego_r.pdb 0x00AF4C90 and FableWin.pdb
//   0x02F8DEE0 ?Reset@?$CCountedPointer@VCProfileManager@@@@QAEXPAVCProfileManager@@@Z; the body stores CCountedPointer<CProfileManager>::DeleteData
//   0x009A73B0 (Ego_r 0x00AF4B90 + FableWin 0x02F8E660, landed under that spelling) as the count block's DeleteFunc; its one caller is
//   CSystemManager::Initialise 0x009A6610 (`ProfileManager.Reset(new CProfileManager)`, member +0xF8), respelt from its CPProfile stand-in.
// Shape: engine/CCountedPointer.h Reset (the 0x00834E40 / 0x0069C3D0 recipe): ReleaseData expanded (its trailing Data store is dead), Data = data,
//   then the count block for a non-null data re-reads Data through `this`; a failed new leaves Info 0.
#include "engine/CCountedPointer.h"
// Reset stores DeleteData's address, so this TU instantiates CCountedPointer<CProfileManager>::DeleteData as a pick-any COMDAT under the retail
//   name of 0x009A73B0; CProfileManager (no shared header; the landed 0x009A6610 and 0x009A73B0 declare it locally) is declared with its
//   out-of-line destructor 0x009F9020 so that copy is the owner's body.
class CProfileManager {
public:
    ~CProfileManager();                       // 0x009F9020 (Ego_r.pdb ??1CProfileManager@@QAE@XZ)
};

template void CCountedPointer<CProfileManager>::Reset(CProfileManager*);
