// CEngineWaterBackgroundSubPatch::CEngineWaterBackgroundSubPatch(const CEngineLandscapeMap* map) -- an empty sub-patch of the map: no buffers, no polygons, buffers deletable, zero extent
// Leaf: ??0CEngineWaterBackgroundSubPatch@@QAE@PBVCEngineLandscapeMap@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BFD420, 88 bytes (+ int3 padding), thiscall, `ret 4`; only caller 0x00BE889A.
// Identity: Ego_r.pdb 00a4bb40 + FableWin.pdb 02e04fd0 ??0CEngineWaterBackgroundSubPatch@@QAE@PBVCEngineLandscapeMap@@@Z; the body stores
//   vtable 0x012A8334 (RTTI .?AVCEngineWaterBackgroundSubPatch@@ : CMovableResource; ??_7CEngineWaterBackgroundSubPatch@@6B@, Ego_d name set),
//   the argument at +0x04 (Map), 1 at +0x44 (DeletableBuffers) and zeroes the rest of the 0x60-byte layout it initialises. The catalog's
//   CLandscapeLayerMesh label is propagated (NAME_FIXES_QUEUE land1122nf279).
// wfb1 (2026-12-01): was a free stand-in on a row-local CLandscapeLayerMesh model that typed the vtable address as a number.
// TU (wfh4, 2026-12-01): the constructor stores the vptr, so this TU emits ??_7CEngineWaterBackgroundSubPatch@@6B@ and a pick-any
//   ??_GCEngineWaterBackgroundSubPatch@@UAEPAXI@Z (retail 0x00BFDC90: ??1 called, then the class delete expanded). The class delete's inline
//   body comes from the header (FABLE_RETAIL_CENGINEWATERBACKGROUNDSUBPATCH_INLINE_DELETE), the same text landed 0x00BFD480 defines itself.
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_WATER_OCCLUSION_ORIGINAL_CHAIN_PASS22          // the class on its retail base CMovableResource
#define FABLE_RETAIL_CENGINEWATERBACKGROUNDSUBPATCH_VIRTUALS        // the virtual destructor, the two private overrides, the class delete
#define FABLE_RETAIL_CENGINEWATERBACKGROUNDSUBPATCH_ACCESSORS       // WaterType as its PDB enum
#define FABLE_RETAIL_CENGINEWATERBACKGROUNDSUBPATCH_CTOR
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER   // NEngineInternal::GPLandscapeRenderer, 0x01436EA8
#define FABLE_RETAIL_CENGINEWATERBACKGROUNDSUBPATCH_INLINE_DELETE   // the class delete's inline body: this TU emits the vtable and its ??_G
#include "engine/CEngineWaterBackgroundSubPatch.h"
#include "engine/CMovableResource.h"

CEngineWaterBackgroundSubPatch::CEngineWaterBackgroundSubPatch(const CEngineLandscapeMap* map)
    : Map(const_cast<CEngineLandscapeMap*>(map))
    , IndexBuffer(0)
    , VertexBuffer(0)
    , PolyCount(0)
    , VertexCount(0)
    , WaterType(WATER_TYPE_NONE)
    , DeletableBuffers(true)
    , OcclusionID(0)
    , MapX(0)
    , MapY(0)
    , Width(0)
    , Height(0)
    , MinZ(0.0f)
    , MaxZ(0.0f)
{
    for (long i = 0; i < 4; ++i) {
        BridgeIndexBuffers[i] = 0;
        BridgeVertexBuffers[i] = 0;
    }
}
