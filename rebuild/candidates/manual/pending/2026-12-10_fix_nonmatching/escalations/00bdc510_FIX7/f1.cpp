// CEngineLandscapeMap::UpdateForeground() -- while the camera is within the foreground fade distance of the map's patch tree: load the
// patch headers once (start the async read of PatchGridWidth * PatchGridHeight file headers, then on completion build the patch array and
// read each header) and update every patch's foreground (FAILED wins, else LOADING if any patch is loading); out of range: drop the
// pending header read and, for a static map, free the patch array (a dynamic map keeps updating its patches). MemoryFreeingLocked is set
// for the duration.
// Leaf: ?UpdateForeground@CEngineLandscapeMap@@QAE?AW4LS_LOADING_STATUS@@XZ
//   (Ego_r.pdb 0x009B5CD0, FableWin.pdb 0x02CC7860). Retail 0x00BDC510, 1131 bytes, `ret`.
// Retail-asm: 0x00BDC552..0x00BDC588 `movss/movhps .. maxps/minps/subps/mulps/shufps/addps/addss` (C3DBoundingBox::CalcShortestDistanceToPointSquared, GEnableSIMD branch)
// Retail-asm-helper: GF_SSE_BOX_DISTANCE_SQUARED
// FIX5 (2026-12-10) re-author. CEngineLandscapeMap and CEngineLandscapePatch have no shared header outside _quarantine/, so under ruling
// RN-FIX1-1 option (a) both are modelled here with the Ego_r.pdb layouts (ghidra_out/struct_layouts_egor.tsv), in the shape of the landed
// sibling rows (FIX3 r5 0x00BF3A90, FIX4 r2 0x00BF4220, FIX5 r2 0x00BDD0E0). Retail CEngineLandscapeMap differs from Ego_r after the
// texture palette (retail CArray 12 bytes, not 16): CreationFlags +0x58, MemoryFreeingLocked +0x5C, IsDynamic +0x5D (FableWin +0x64 / +0x65).
// Statement order from FableWin.pdb 0x02CC7860; the release build drops its two error-message ASSERTs but keeps the range check of the
// patch count (FAILED). Distance: C3DBoundingBox::CalcShortestDistanceToPointSquared defined as in landed 0x00B46280 / FIX4 r2 0x00BF4220.
#include "fable_compiler.h"
#include "engine/C3DBoundingBoxSSE.h"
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
#include "engine/CEngineLandscapeRenderer.h"
#include "engine/CEngineCamera.h"
#include "engine/NEngineInternal.h"
#include "engine/CCountedPointer.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CBankFileAsyncData.h"
#include "engine/CBankFileAsyncEntry.h"
#include "engine/EThreadedFilePriority.h"

extern bool GEnableSIMD;                             // 0x013D2880
extern long StaticMapLoadingPriority;                // 0x0139A728 (Ego_r / FableWin public ?StaticMapLoadingPriority@@3JA)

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

class CEngineLandscapeMap;
class CEngineMap;
class CGraphicDataBank;
class CEngineStaticMapFileBlockManager;
class CLandscapeLayerMesh;
class CWaterPatchMesh;
// Ego_r.pdb CLandscapeBackgroundTreeNode leading members are not needed: only its BoundingBox (+0xA8, Ego_r / FIX3 r2 header) is read.
class CLandscapeBackgroundTreeNode {
public:
    const C3DBoundingBox& PeekBoundingBox() { return *(const C3DBoundingBox*)((const char*)this + 0xA8); }
};
class CEngineLandscapePatch : public CMovableResource {
public:
    static void* __fastcall operator new[](unsigned int size, CMovableResource* owner);    // 0x00BF36C0 (??_U, FableWin / Ego_r)
    static void __fastcall operator delete[](void* p, CMovableResource* owner);           // ??_V..PAVCMovableResource (FableWin / Ego_r)
    static void __fastcall operator delete[](void* p);                                    // ??_V..@SIXPAX@Z (FableWin)
    CEngineLandscapePatch();                                                              // 0x00BF3A10
    virtual ~CEngineLandscapePatch();
    void Initialise(CEngineLandscapeMap* map, long x, long y);                            // 0x00BF3700
    void LoadHeader(CMemoryDataInputStream& stream);                                      // 0x00BF3A90
    LS_LOADING_STATUS UpdateForeground(CCountedPointer<CBankFileAsyncEntry> async_entry); // 0x00BF4220
    // Ego_r.pdb / FableWin.pdb ?GetFileHeaderSize@CEngineLandscapePatch@@SIJXZ (static fastcall; expanded in retail: the 36-byte CFileHeader).
    static long __fastcall GetFileHeaderSize() { return 36; }
private:
    virtual void RelocateData(long, void*, void*, long);                                 // Ego_r / FableWin ?RelocateData@CEngineLandscapePatch@@EAEXJPAX0J@Z
    virtual bool CanRelocateData(long) const;                                             // Ego_r / FableWin ?CanRelocateData@CEngineLandscapePatch@@EBE_NJ@Z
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
// Ego_r.pdb CEngineTexturePalette (retail 24 bytes: the CArray is 12).
class CEngineTexturePalette {
public:
    CGraphicDataBank* Bank;
    unsigned char Palette[0xc];                                          // CArray<CEngineTexturePalette::CPaletteEntry>
    unsigned long DefaultIndex;
    bool RetailVersion;
};
class CEngineLandscapeMap : public CMovableResource {                     // RTTI base CMovableResource@0 (ghidra_out/rtti_bases.tsv)
public:
    struct CMapFileHeader {                                              // Ego_r.pdb CMapFileHeader (20 bytes)
        long TexturePaletteFilePointer;
        long TexturePaletteSize;
        long PatchesFilePointer;
        long PatchTreeFileBlockPos;
        long PatchTreeFileBlockSize;
    };
    virtual ~CEngineLandscapeMap();
    LS_LOADING_STATUS UpdateForeground();
private:
    virtual void RelocateData(long, void*, void*, long);                                 // 0x00BDC130
    virtual bool CanRelocateData(long) const;                                             // 0x00BDC140
public:
    // Ego_r.pdb ?ClearLoadingPatches@CEngineLandscapeMap@@QAEXXZ (0x009B4A70; expanded in retail 0x00BDC8B1).
    void ClearLoadingPatches()
    {
        if (!LoadingPatches.IsNull())
            CBankFileAsyncData::DiscardAsyncData(LoadingPatches);
    }
    CLandscapeBackgroundTreeNode* PatchTree;
    CEngineLandscapePatch* Patches;
    long PatchGridWidth;
    long PatchGridHeight;
    CEngineMap* Map;
    CCountedPointer<CBankFileAsyncEntry> MapFileEntry;
    CEngineStaticMapFileBlockManager* FileBlockManager;
    CMapFileHeader MapFileHeader;
    CCountedPointer<CBankFileAsyncData> LoadingPatches;
    CEngineTexturePalette TexturePalette;
    long CreationFlags;
    bool MemoryFreeingLocked;
    bool IsDynamic;
    bool PatchTreeBaseLoading;
};
FABLE_STATIC_ASSERT(offsetof(CEngineLandscapeMap, MapFileEntry) == 0x18);
FABLE_STATIC_ASSERT(offsetof(CEngineLandscapeMap, MapFileHeader) == 0x24);
FABLE_STATIC_ASSERT(offsetof(CEngineLandscapeMap, LoadingPatches) == 0x38);
FABLE_STATIC_ASSERT(offsetof(CEngineLandscapeMap, MemoryFreeingLocked) == 0x5C);
FABLE_STATIC_ASSERT(offsetof(CEngineLandscapeMap, IsDynamic) == 0x5D);

LS_LOADING_STATUS CEngineLandscapeMap::UpdateForeground()
{
    MemoryFreeingLocked = true;
    const C3DVector& camera_pos = NEngineInternal::GPCamera->PeekCameraPos();
    if (PatchTree) {
        const CEngineLandscapeRenderer::CLandscapeSettings& settings = NEngineInternal::GPLandscapeRenderer->GetSettings();
        if (PatchTree->PeekBoundingBox().CalcShortestDistanceToPointSquared(camera_pos) < GFSqr(settings.ForegroundFadeEnd)) {
            if (!Patches && MapFileEntry.get()) {
                if (LoadingPatches.IsNull()) {
                    if (!MapFileHeader.PatchesFilePointer) {
                        MemoryFreeingLocked = false;
                        return LS_LOADING_STATUS_SUCCESS;
                    }
                    long size = PatchGridWidth * PatchGridHeight * CEngineLandscapePatch::GetFileHeaderSize();
                    LoadingPatches = MapFileEntry->BeginReadDataAutoAlloc(MapFileHeader.PatchesFilePointer, size,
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
                __int64 count_check = (__int64)(PatchGridWidth * PatchGridHeight);
                if (count_check < 0 || count_check > 0x7fffffff) {
                    MemoryFreeingLocked = false;
                    return LS_LOADING_STATUS_FAILED;
                }
                if (0) ; else for (long y = 0; y < PatchGridHeight; ++y) {
                    if (0) ; else for (long x = 0; x < PatchGridWidth; ++x) {
                        Patches[y * PatchGridWidth + x].Initialise(this, x * 16, y * 16);
                        Patches[y * PatchGridWidth + x].LoadHeader(stream);
                    }
                }
                LoadingPatches.Reset(0);
            }
            if (Patches) {
                LS_LOADING_STATUS status = LS_LOADING_STATUS_SUCCESS;
                if (0) ; else for (long y = 0; y < PatchGridHeight; ++y) {
                    if (0) ; else for (long x = 0; x < PatchGridWidth; ++x) {
                        LS_LOADING_STATUS patch_status = Patches[y * PatchGridWidth + x].UpdateForeground(MapFileEntry);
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
    }
    ClearLoadingPatches();
    if (Patches) {
        if (IsDynamic) {
            if (0) ; else for (long y = 0; y < PatchGridHeight; ++y)
                if (0) ; else for (long x = 0; x < PatchGridWidth; ++x)
                    Patches[y * PatchGridWidth + x].UpdateForeground(MapFileEntry);
        } else {
            delete [] Patches;
            Patches = 0;
        }
    }
    MemoryFreeingLocked = false;
    return LS_LOADING_STATUS_SUCCESS;
}
