// CCountedPointer<CTCLightningNode::CLightningBranch>::DeleteData(void* data) -- the counted pointer's per-type deleter for a lightning branch: destroy it and free it
// Leaf: ?DeleteData@?$CCountedPointer@VCLightningBranch@CTCLightningNode@@@@SIXPAX@Z
// Retail 0x007F3F00, 23 bytes (+ int3 padding to 32), plain `ret` (static __fastcall: the object in ecx).
// Name: Ego_r.pdb 0x007ED1C0 and FableWin.pdb 0x027B1310 `?DeleteData@?$CCountedPointer@VCLightningBranch@CTCLightningNode@@@@SIXPAX@Z`.
//   Each PDB has only this one name at that address; the body is the only retail one that null-tests, calls ~CLightningBranch 0x007F2360 and
//   frees (0x007F2360's other caller is the scalar deleting destructor 0x007F3DC0): not an ICF fold of another DeleteData<T>.
//   NFB7 (2026-12-08) respelt the made-up `?OnDie@@YIXPAVCTCMapwho@@@Z` (a local CTCMapwho stand-in) to this name.
// Identity: its one retail reference is `mov dword ptr [eax+4], 0x007F3F00` (0x007F3F86) in the CCountedPointer<CLightningBranch>(T*)
//   constructor 0x007F3F60 (the count block's DeleteFunc).
// Shape: the shared CCountedPointer<T>::DeleteData body `delete static_cast<T*>(data)` with T = CTCLightningNode::CLightningBranch
//   (engine/CTCLightningNode.h; FABLE_RETAIL_CTCLIGHTNINGNODE_BRANCH_DTOR_DECL declares ??1CLightningBranch@CTCLightningNode@@QAE@XZ out of line,
//   so it is called, then operator delete 0x00BFE9BC); explicit instantiation of the member alone (the landed 0x00443500 / 0x006BAA70 form).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCLIGHTNINGNODE_FRAMEUPDATE
#define FABLE_RETAIL_CTCLIGHTNINGNODE_BRANCH_DTOR_DECL
#include "engine/CCountedPointer.h"
#include "engine/CThing.h"
#include "engine/CTCLightningNode.h"

template void FABLE_FASTCALL CCountedPointer<CTCLightningNode::CLightningBranch>::DeleteData(void*);
