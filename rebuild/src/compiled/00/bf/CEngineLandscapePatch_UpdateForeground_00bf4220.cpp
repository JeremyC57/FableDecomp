// Row 0x00BF4220 CEngineLandscapePatch::UpdateForeground (retail leaf
// ?UpdateForeground@CEngineLandscapePatch@@QAE?AW4LS_LOADING_STATUS@@V?$CCountedPointer@VCBankFileAsyncEntry@@@@@Z, Ego_r.pdb 0x00A38CF0 and
// FableWin.pdb 0x02DF98A0; FableWin locals async_entry, was_in_foreground_range, camera_pos, distance_from_camera_squared, status).
// Leaf: ?UpdateForeground@CEngineLandscapePatch@@QAE?AW4LS_LOADING_STATUS@@V?$CCountedPointer@VCBankFileAsyncEntry@@@@@Z
// Retail-asm: 0x00BF425E..0x00BF4298 `movss xmm0,[ecx+8] ; movhps xmm0,[ecx] ; movss xmm1,[ecx+14h] ; movhps xmm1,[ecx+0Ch] ; ... ; maxps xmm2,xmm0 ; minps xmm2,xmm1 ; subps xmm2,xmm3 ; mulps xmm2,xmm2 ; shufps xmm2,xmm2,0B0h ; addps xmm2,xmm3 ; shufps xmm2,xmm2,3 ; addss xmm2,xmm3 ; movss [esp+10h],xmm2` -- C3DBoundingBox::CalcShortestDistanceToPointSquared's hand SSE kernel behind GEnableSIMD 0x013D2880 (box and point pointers spilled to [esp+0Ch] / [esp+8] and reloaded because the asm names them), the same kernel as landed 0x00BF7DF0 / 0x00B46280; the x87 branch (0x00BF42A7..) is the C++ fallback.
// Retail-asm-helper: GF_SSE_BOX_DISTANCE_SQUARED
// The row has no asm of its own: the kernel is the shared engine/C3DBoundingBoxSSE.h (byte-matching path + FABLE_PORTABLE twin).
// CEngineLandscapePatch has no shared header outside _quarantine/, so under ruling RN-FIX1-1 option (a) it is modelled here with the Ego_r
// layout (ghidra_out/struct_layouts_egor.tsv, sizeof 72), as landed siblings 0x00BF3A90 / 0x00BF4130 do; CEngineLandscapeMap (also
// quarantined) is declared with the one member this row calls. LS_LOADING_STATUS: Ego_r.pdb / FableWin.pdb LF_ENUM (SUCCESS 1, LOADING 2,
// FAILED 3).
// Body in FableWin statement order. TLC retail differs from Ego_r / FableWin in two places, both reproduced: there is no
// BuildForegroundVertexBuffers call when FileDataSize <= 0 and no DeleteForegroundVertexBuffers call when leaving range (neither function
// is in the retail function manifest; the vertex-buffer path is gone). ClearLoadingPatch (Ego_r.pdb / FableWin.pdb ?ClearLoadingPatch@CEngineLandscapePatch@@AAEXXZ) is
// inline here (out of line in Ego_r 0x00A37BF0): CBankFileAsyncData::DiscardAsyncData(LoadingPatch) 0x009D68A0. GetSettings / PeekCameraPos / GFSqr are inline header accessors.
#include "fable_compiler.h"
#include "engine/C3DBoundingBoxSSE.h"
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GETSETTINGS
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#define FABLE_RETAIL_CENGINECAMERA_POSITION
#define FABLE_RETAIL_CWATERPATCHMESH
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#include "engine/C3DVector.h"
#include "engine/C3DBoundingBox.h"
#include "engine/CEngineLandscapeRenderer.h"
#include "engine/CEngineCamera.h"
#include "engine/NEngineInternal.h"
#include "engine/CCountedPointer.h"
#include "engine/CWaterPatchMesh.h"
#include "engine/CBankFileAsyncData.h"
class CBankFileAsyncEntry;

extern bool GEnableSIMD;                             // 0x013D2880

// the engine's C3DBoundingBox::CalcShortestDistanceToPointSquared (Ego_r QBEMABVC3DVector@@@Z), expanded in place
FABLE_FORCEINLINE float C3DBoundingBox::CalcShortestDistanceToPointSquared(const C3DVector& point) const
{
    if (GEnableSIMD) {
        float result;
        GF_SSE_BOX_DISTANCE_SQUARED(this, point, result);
        return result;
    }
    C3DVector closest(point);
    if (closest.X < MinCoord.X)
        closest.X = MinCoord.X;
    else if (closest.X > MaxCoord.X)
        closest.X = MaxCoord.X;
    if (closest.Y < MinCoord.Y)
        closest.Y = MinCoord.Y;
    else if (closest.Y > MaxCoord.Y)
        closest.Y = MaxCoord.Y;
    if (closest.Z < MinCoord.Z)
        closest.Z = MinCoord.Z;
    else if (closest.Z > MaxCoord.Z)
        closest.Z = MaxCoord.Z;
    return (point - closest).GetSquaredMagnitude();
}

enum LS_LOADING_STATUS { LS_LOADING_STATUS_SUCCESS = 1, LS_LOADING_STATUS_LOADING = 2, LS_LOADING_STATUS_FAILED = 3 };

class CEngineLandscapeMap {
public:
    bool IsBackgroundAtFullDetailInArea(long x, long y, long width, long height) const;   // 0x00BDC150
};
class CLandscapeLayerMesh;
class CEngineLandscapePatch : public CMovableResource {
public:
    LS_LOADING_STATUS UpdateForeground(CCountedPointer<CBankFileAsyncEntry> async_entry);   // 0x00BF4220
private:
    LS_LOADING_STATUS LoadForegroundPatch(CCountedPointer<CBankFileAsyncEntry> async_entry);  // 0x00BF3B60
    bool LoadTextures(float distance_from_camera_squared);             // 0x00BF4130
    void DeleteLayerMeshes();                                          // 0x00BF3790
    void ClearLoadingPatch() { CBankFileAsyncData::DiscardAsyncData(LoadingPatch); }
public:
    CEngineLandscapeMap* Map;
    CLandscapeLayerMesh* LayerMeshList;
    unsigned short* FastAccessTextureIDs;
    unsigned short FastAccessTextureIDCount;
    CWaterPatchMesh* WaterPatch;
    long FilePos;
    long FileDataSize;
    C3DBoundingBox BoundingBox;
    unsigned short MapX;
    unsigned short MapY;
    bool TexturesLoaded : 1;
    bool HasForegroundVB : 1;
    bool ForegroundCanDraw : 1;
    bool InForegroundRange : 1;
    bool ForegroundNeeded : 1;
    CCountedPointer<CBankFileAsyncData> LoadingPatch;
};
FABLE_STATIC_ASSERT(sizeof(CEngineLandscapePatch) == 72);
FABLE_STATIC_ASSERT(offsetof(CEngineLandscapePatch, FileDataSize) == 28);
FABLE_STATIC_ASSERT(offsetof(CEngineLandscapePatch, BoundingBox) == 32);
FABLE_STATIC_ASSERT(offsetof(CEngineLandscapePatch, MapX) == 56);
FABLE_STATIC_ASSERT(offsetof(CEngineLandscapePatch, LoadingPatch) == 64);

LS_LOADING_STATUS CEngineLandscapePatch::UpdateForeground(CCountedPointer<CBankFileAsyncEntry> async_entry)
{
    if (!ForegroundNeeded)
        return LS_LOADING_STATUS_SUCCESS;
    const C3DVector& camera_pos = NEngineInternal::GPCamera->PeekCameraPos();
    bool was_in_foreground_range = InForegroundRange;
    float distance_from_camera_squared = BoundingBox.CalcShortestDistanceToPointSquared(camera_pos);
    if (distance_from_camera_squared < GFSqr(NEngineInternal::GPLandscapeRenderer->GetSettings().ForegroundFadeEnd)) {
        InForegroundRange = true;
        if (!ForegroundCanDraw) {
            if (!HasForegroundVB && FileDataSize > 0) {
                LS_LOADING_STATUS status = LoadForegroundPatch(async_entry);
                if (status == LS_LOADING_STATUS_FAILED) {
                    DeleteLayerMeshes();
                    if (WaterPatch)
                        WaterPatch->ReleaseBuffers();
                    return LS_LOADING_STATUS_FAILED;
                }
                if (status == LS_LOADING_STATUS_LOADING)
                    return LS_LOADING_STATUS_LOADING;
            }
            if (!TexturesLoaded)
                LoadTextures(distance_from_camera_squared);
            if (TexturesLoaded) {
                if (Map->IsBackgroundAtFullDetailInArea(MapX, MapY, 16, 16))
                    ForegroundCanDraw = true;
            }
        } else if (HasForegroundVB) {
            LoadTextures(distance_from_camera_squared);
        }
    } else if (was_in_foreground_range) {
        if (FileDataSize > 0)
            DeleteLayerMeshes();
        if (WaterPatch)
            WaterPatch->ReleaseBuffers();
        ClearLoadingPatch();
        InForegroundRange = false;
        ForegroundCanDraw = false;
        TexturesLoaded = false;
    }
    return LS_LOADING_STATUS_SUCCESS;
}
