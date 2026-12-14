// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_LANDSCAPE_PATCH_DELETE_FORWARDERS_PASS32
#include <new>
void* __cdecl operator new[](size_t) throw(std::bad_alloc);
void __cdecl operator delete[](void*) throw();
// CEngineLandscapeMap::UpdateForeground() -- while the camera is within the foreground fade distance of the map's patch tree: load the
// patch headers once (start the async read of PatchGridWidth * PatchGridHeight file headers, then on completion build the patch array and
// read each header) and update every patch's foreground (FAILED wins, else LOADING if any patch is loading); out of range: drop the
// pending header read and, for a static map, free the patch array (a dynamic map keeps updating its patches). MemoryFreeingLocked is set
// for the duration.
// These standard array operator declarations identify the retail MSVCR71 import thunks.
// Leaf: ?UpdateForeground@CEngineLandscapeMap@@QAE?AW4LS_LOADING_STATUS@@XZ
//   (Ego_r.pdb 0x009B5CD0, FableWin.pdb 0x02CC7860). Retail 0x00BDC510, 1134 bytes, `ret`.
// Retail-asm: 0x00BDC552..0x00BDC588 `movss/movhps .. maxps/minps/subps/mulps/shufps/addps/addss` (C3DBoundingBox::CalcShortestDistanceToPointSquared, GEnableSIMD branch)
// Retail-asm-helper: GF_SSE_BOX_DISTANCE_SQUARED
// The shared engine/CEngineLandscapeMap.h and engine/CEngineLandscapePatch.h supply the two retail class layouts.
// The neighboring map and patch renderer objects verify their offsets independently. The retail texture palette's
// 12-byte CArray places CreationFlags at +0x58, MemoryFreeingLocked at +0x5C and IsDynamic at +0x5D.
// The original FableWin layout places the last two fields at +0x64 and +0x65.
// Statement order from FableWin.pdb 0x02CC7860; the release build drops its two error-message ASSERTs but keeps the range check of the
// patch count (FAILED). Distance: C3DBoundingBox::CalcShortestDistanceToPointSquared in FableWin.pdb's shape (0x02CD3120: the SIMD arm,
// else a copy of the point clamped per axis with ??$GFLimit@MMM@@YIXAAMABM1@Z 0x01A6F480, then (pos - closest).GetSquaredMagnitude());
// code-identical here to the hand-expanded clamp of landed 0x00B46280 / 0x00BF4220 (agent FAB2).
#define FABLE_RETAIL_UPDATEAI_VECTOR_SUB_PASS29
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_C3DVECTOR_SQUAREDMAGNITUDE_XYZ
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_LANDSCAPE_DEBUG_REPORT_PASS32
#define FABLE_RETAIL_CARRAY_DEBUG_MESSAGE_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "fable_compiler.h"
#include "engine/CDebugManager.h"
#include "engine/CSystemManager.h"

#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GETSETTINGS
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#define FABLE_RETAIL_CENGINECAMERA_POSITION
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#define FABLE_RETAIL_CBANKFILEASYNCENTRY_WATER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_ENTRYDATASIZE
#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_ASSIGN_DECL_ONLY
#include "engine/C3DVector.h"
#include "engine/C3DBoundingBox.h"
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "fable_assert.h"
#include "engine/GFLimit.h"
#include "engine/CEngineLandscapeRenderer.h"
#define FABLE_RETAIL_CPLANE_ACCESSORS
#define FABLE_RETAIL_CENGINECAMERA_CLIPWORLDSPACEBOUNDINGBOX_BOX
#include "engine/CEngineCamera.h"
#include "engine/NEngineInternal.h"
#include "engine/CCountedPointer.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CBankFileAsyncData.h"
#include "engine/CBankFileAsyncEntry.h"
#include "engine/EThreadedFilePriority.h"

extern bool GEnableSIMD;                             // 0x013D2880
extern long StaticMapLoadingPriority;                // 0x0139A728 (Ego_r / FableWin public ?StaticMapLoadingPriority@@3JA)

// The adjacent patch renderer supplies the same distance and clip helpers.
#define FABLE_RETAIL_CENGINELANDSCAPEPATCH_RENDER_FOREGROUND_PASS32
#include "engine/C3DBoundingBoxSSE.h"

class CEngineLandscapeMap;
class CEngineMap;
class CGraphicDataBank;
class CEngineStaticMapFileBlockManager;
class CLandscapeLayerMesh;
class CWaterPatchMesh;
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_PASS22_ISPATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_PASS22
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_PEEKBOUNDINGBOX
#include "engine/CLandscapeBackgroundTreeNode.h"

#include "engine/CEngineLandscapeMap.h"

LS_LOADING_STATUS CEngineLandscapeMap::UpdateForeground()
{
    if (false && !(!MemoryFreeingLocked) && GFGetSystemManager()->GetDebugManager()->DoErrorMessage(CCharString("!MemoryFreeingLocked"), CCharString(""), CWideString(L"Engine_Landscape_Map.cpp"), 170, NDebugManager::ERROR_TYPE_CRITICAL) && IsDebuggerPresent()) __debugbreak();
    MemoryFreeingLocked = true;
    const C3DVector& campos = NEngineInternal::GPCamera->PeekCameraPos();
    if (PatchTree && PatchTree->PeekBoundingBox().CalcShortestDistanceToPointSquared(campos)
            < (GFSqr(NEngineInternal::GPLandscapeRenderer->GetSettings().ForegroundFadeEnd))) {
            if (!Patches) {
                if (false && !(!IsDynamic) && GFGetSystemManager()->GetDebugManager()->DoErrorMessage(CCharString("!IsDynamic"), CCharString(""), CWideString(L"Engine_Landscape_Map.cpp"), 179, NDebugManager::ERROR_TYPE_CRITICAL) && IsDebuggerPresent()) __debugbreak();
                if (MapFileEntry.get()) {
                if (LoadingPatches.IsNull()) {
                    if (!MapFileHeader.PatchesFilePointer) {
                        MemoryFreeingLocked = false;
                        return LS_LOADING_STATUS_SUCCESS;
                    }
                    long header_size = PatchGridWidth * PatchGridHeight * CEngineLandscapePatch::GetFileHeaderSize();
                    LoadingPatches = MapFileEntry->BeginReadDataAutoAlloc(MapFileHeader.PatchesFilePointer, header_size,
                                                                          (EThreadedFilePriority)StaticMapLoadingPriority);
                    MemoryFreeingLocked = false;
                    return LS_LOADING_STATUS_LOADING;
                }
                if (!LoadingPatches->IsFinished()) {
                    MemoryFreeingLocked = false;
                    return LS_LOADING_STATUS_LOADING;
                }
                CMemoryDataInputStream stream(LoadingPatches->GetData(), LoadingPatches->GetLength());
                Patches = new (this) CEngineLandscapePatch[PatchGridWidth * PatchGridHeight];
                if (!Patches) {
                    MemoryFreeingLocked = false;
                    return LS_LOADING_STATUS_FAILED;
                }
                __int64 overflow_check = (__int64)(PatchGridWidth * PatchGridHeight);
                if (overflow_check < 0 || overflow_check > 0x7fffffff) {
                    // Editor Engine_Landscape_Map.cpp line 216. Release suppresses the report.
                    if (false && GFGetSystemManager()->GetDebugManager()->DoErrorMessage(
                            CCharString(""), CCharString("PREfix security check - 'PatchGridWidth * PatchGridHeight' causing buffer overflow/underflow."),
                            CWideString(L"Engine_Landscape_Map.cpp"), 216, NDebugManager::ERROR_TYPE_CRITICAL) && IsDebuggerPresent())
                        __debugbreak();
                    MemoryFreeingLocked = false;
                    return LS_LOADING_STATUS_FAILED;
                }
                for (long y = 0; y < PatchGridHeight; ++y) {
                    for (long x = 0; x < PatchGridWidth; ++x) {
                        Patches[y * PatchGridWidth + x].Initialise(this, x * 16, y * 16);
                        Patches[y * PatchGridWidth + x].LoadHeader(stream);
                    }
                }
                LoadingPatches.Reset(0);
                }
            }
            if (Patches) {
                LS_LOADING_STATUS status = LS_LOADING_STATUS_SUCCESS;
                for (long patchy = 0; patchy < PatchGridHeight; ++patchy) {
                    for (long patchx = 0; patchx < PatchGridWidth; ++patchx) {
                        LS_LOADING_STATUS patch_status = Patches[patchy * PatchGridWidth + patchx].UpdateForeground(MapFileEntry);
                        if (patch_status == LS_LOADING_STATUS_FAILED) {
                            MemoryFreeingLocked = false;
                            return LS_LOADING_STATUS_FAILED;
                        }
                        if (patch_status == LS_LOADING_STATUS_LOADING)
                            status = LS_LOADING_STATUS_LOADING;
                    }
                }
                MemoryFreeingLocked = false;
                return status;
            }
            MemoryFreeingLocked = false;
            return LS_LOADING_STATUS_SUCCESS;
    }
    ClearLoadingPatches();
    if (Patches) {
        if (IsDynamic) {
            for (long patchy = 0; patchy < PatchGridHeight; ++patchy)
                for (long patchx = 0; patchx < PatchGridWidth; ++patchx)
                    Patches[patchy * PatchGridWidth + patchx].UpdateForeground(MapFileEntry);
        } else {
            delete [] Patches;
            Patches = 0;
        }
    }
    MemoryFreeingLocked = false;
    return LS_LOADING_STATUS_SUCCESS;
}
