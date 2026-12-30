// CResourceList::FrameEnd() -- advances the frame counter and clears the per-frame unload count
// Leaf: ?FrameEnd@CResourceList@@QAEXXZ
// Retail: Fable.exe 0x009FC150, 11 bytes: `inc dword ptr [ecx+2Ch] ; mov dword ptr [ecx+38h],0 ; ret`.
// Identity: Ego_r.pdb and FableWin.pdb. Members from engine/CResourceList.h: CurrentFrame +0x2C, UnloadedThisFrame +0x38.
// Unit: two ordinary functions of lib_resource_bank.obj (Ego_r.pdb), in the order of Fable.exe: this one and CResourceBank::FrameEnd 0x009FC430,
//   where the compiler expands it twice. The notes on that one stand in its row, which includes this file.
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST_FRAME_END_PASS33
#include "engine/CResourceBank.h"

void CResourceList::FrameEnd()
{
    CurrentFrame++;
    UnloadedThisFrame = 0;
}

void CResourceBank::FrameEnd()
{
    ResourceList.FrameEnd();
    LoadingQueue.FrameEnd();
}
