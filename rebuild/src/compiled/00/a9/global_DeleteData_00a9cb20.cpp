// CCountedPointer<C3DMeshFileRootChunk>::DeleteData(void* data) -- the counted pointer's deleter: `delete static_cast<C3DMeshFileRootChunk*>(data)` through the virtual (scalar deleting) destructor
// Leaf: ?DeleteData@?$CCountedPointer@VC3DMeshFileRootChunk@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A9CB20, 11 bytes: test ecx,ecx ; je ; mov eax,[ecx] ; push 1 ; call [eax] ; ret (polymorphic T).
// Name (LF3 link-first, 2026-12-19): FableWin.pdb ?DeleteData@?$CCountedPointer@VC3DMeshFileRootChunk@@@@SIXPAX@Z (static __fastcall; one PDB name set, used as proven);
//   the landed caller 0x00A9B640 (Info = new CCPPointerInfo(1, DeleteData, Data)) binds this spelling here; same form as the landed
//   CCountedPointer<CFontDataBank>::DeleteData 0x009E2960. Was the shared stand-in ?DeleteData@@YIXPAUAutoTinyVirtualObject@@@Z (17 rows).
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#include "engine/C3DMeshFileRootChunk.h"
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<C3DMeshFileRootChunk>::DeleteData(void*);
