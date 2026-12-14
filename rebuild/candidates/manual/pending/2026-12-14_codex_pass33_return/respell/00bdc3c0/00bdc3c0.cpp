// Leaf: ?OnMapVisibilityChanged@CEngineLandscapeMap@@QAEX_N@Z
// Flags: /O2 /Oy /W3
#include <new>
void __cdecl operator delete[](void*) throw();
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#define FABLE_RETAIL_LANDSCAPE_PATCH_DELETE_FORWARDERS_PASS32
#define FABLE_RETAIL_MAP_VISIBILITY_PASS33
#define FABLE_RETAIL_CENGINESTATICMAPFILEBLOCKMANAGER_RELEASEREQUEST
#define FABLE_RETAIL_CENGINESTATICMAPFILEBLOCKMANAGER_DELETEUNUSEDBLOCKS
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_PASS22_ISPATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_PASS22
#include "engine/CEngineLandscapeMap.h"
#include "engine/CEngineStaticMapFileBlockManager.h"
#include "engine/CLandscapeBackgroundTreeNode.h"

void CEngineLandscapeMap::OnMapVisibilityChanged(bool visible)
{
    if (!visible) {
        ClearLoadingPatches();
        if (!IsDynamic) {
            if (Patches) {
                delete[] Patches;
                Patches = 0;
            }
            if (PatchTreeBaseLoading) {
                FileBlockManager->ReleaseRequest(MapFileHeader.PatchTreeFileBlockPos);
                PatchTreeBaseLoading = false;
            }
            delete PatchTree;
            PatchTree = 0;
        }
        if (FileBlockManager)
            FileBlockManager->DeleteUnusedBlocks();
    }
}
