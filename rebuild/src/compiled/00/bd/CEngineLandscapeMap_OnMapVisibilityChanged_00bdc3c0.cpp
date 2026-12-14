// CEngineLandscapeMap::OnMapVisibilityChanged(bool visible) -- when the map stops being visible: abandons async patch loading and, for a static map, frees the patch array, the outstanding base-load request and the background patch tree; then lets the block manager drop finished requests
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BDC3C0, length 133 bytes (`ret 4`).
// Callees: DiscardAsyncData @ 0x009D68A0 (`__fastcall`), operator delete[] @ 0x00BFEB1C / the patch vector-deleting destructor (slot 0
// with 3), CEngineStaticMapFileBlockManager::ReleaseRequest(long) @ 0x00BE0400, the tree's deleting destructor (slot 0 with 1), the
// block manager's finished-request sweep @ 0x00BE04F0 (thiscall on +0x20; manifest "BankFileList_RemoveFinished").
// Layout: PDB CEngineLandscapeMap (120 bytes) with the retail offsets (TexturePalette and the flags 4 bytes lower than the PDB:
// PatchTree +0x04, Patches +0x08 (array new[] of polymorphic CEngineLandscapePatch), MapFileEntry CCountedPointer +0x18/+0x1C,
// FileBlockManager +0x20, MapFileHeader +0x24 (word 3 = +0x30 is the outstanding base-load request), LoadingPatches
// CCountedPointer +0x38, IsDynamic +0x5D, PatchTreeBaseLoading +0x5E); the landed candidates/landscape_map_open_compiled.h agrees on
// +0x18..+0x40. The CCountedPointer block is {count, pointer-to-member release, object} (`mov ecx,[eax+8] ; call [eax+4]`).
// Shape: the patch array is reset only when present (`if (Patches) { delete[] Patches; Patches = 0; }`: the store sits inside the
// non-null arm), the tree unconditionally (`delete PatchTree; PatchTree = 0;`); the flag tests are `mov al,[..] ; test al,al`.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00bdc3c0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
