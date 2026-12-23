// CEngineResourceManager::FrameEnd(const CEngineComponentParams&) -- the engine component's end of frame: the overload without arguments, 0x00B3B870
// Leaf: ?FrameEnd@CEngineResourceManager@@UAEXABVCEngineComponentParams@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B3EC90, 8 bytes. Slot 2 of vftable 0x012A1B3C; Ego_r.pdb and FableWin.pdb.
//   Was ?ChangeTextureColourDepth@CFrontendGameComponent_00495610@@QAEXJ@Z (the name of a function with the same bytes, 0x00495610).
#define FABLE_RETAIL_VT_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CENGINERESOURCEMANAGER_FRAMEEND
#include "engine/CEngineResourceManager.h"

void CEngineResourceManager::FrameEnd(const CEngineComponentParams&)
{
    FrameEnd();
}