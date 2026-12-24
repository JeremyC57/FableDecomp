// CEngineLandscapeMemoryManager::SetAlignedVirtualBlockMovableResource(void* block, CMovableResource* resource) -- does nothing in retail (`ret 8`).
// Leaf: ?SetAlignedVirtualBlockMovableResource@CEngineLandscapeMemoryManager@@QAEXPAXPAVCMovableResource@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BD9AE0.
// Identity: Ego_r.pdb + FableWin.pdb. The object's first functions stand in the same order in Ego_r (SetVirtualBlockMovableResource 0x009C2220, FrameStart,
//   SetAlignedVirtualBlockMovableResource 0x009C2250, AllocVirtual) and in retail (0x00BD9AB0 .. 0x00BD9AE0, 0x00BD9AF0); every caller passes a block of
//   landscape memory and the resource that owns it, after a relocation.
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_SETALIGNEDVIRTUALBLOCKMOVABLERESOURCE
#include "engine/CEngineLandscapeMemoryManager.h"

void CEngineLandscapeMemoryManager::SetAlignedVirtualBlockMovableResource(void* block, CMovableResource* resource)
{
}
