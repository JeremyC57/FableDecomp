#ifndef FABLE_ENGINE_CENGINELANDSCAPEMAP_PASS32_H
#define FABLE_ENGINE_CENGINELANDSCAPEMAP_PASS32_H
#include <stddef.h>
#include "engine/C3DBoundingBox.h"
#ifdef FABLE_RETAIL_CENGINELANDSCAPEPATCH_RENDER_FOREGROUND_PASS32
#include "engine/CEngineCamera.h"
namespace NEngineInternal { extern CEngineCamera* GPCamera; }
#endif
#include "engine/CArray.h"
#include "engine/CMovableResource.h"
#include "engine/CCountedPointer.h"
#include "engine/CRGBColour.h"
#include "engine/CBankFileAsyncData.h"
class CMemoryDataInputStream;
class CBankFileAsyncEntry;
class CEngineLandscapeMap;
class CEngineMap;
class CGraphicDataBank;
class CEngineStaticMapFileBlockManager;
class CLandscapeLayerMesh;
class CWaterPatchMesh;
class CLandscapeBackgroundTreeNode;
class CEngineLandscapeLODMap;
class CLandscapeBackgroundDynamicBuildTemplate;
enum LS_LOADING_STATUS { LS_LOADING_STATUS_SUCCESS = 1, LS_LOADING_STATUS_LOADING = 2, LS_LOADING_STATUS_FAILED = 3 };
class CEngineLandscapePatch : public CMovableResource {
public:
    static void* __fastcall operator new[](unsigned int size, CMovableResource* owner);    // 0x00BF36C0 (??_U, FableWin / Ego_r)
    static void __fastcall operator delete[](void* p, CMovableResource* owner);           // ??_V..PAVCMovableResource (FableWin / Ego_r)
#ifdef FABLE_RETAIL_LANDSCAPE_PATCH_DELETE_FORWARDERS_PASS32
    // The native vector-deleting destructor at 00BDD3E0 forwards the block and a null owner.
    static void __fastcall operator delete(void* block, CMovableResource* owner);
    static void __fastcall operator delete(void* block) { operator delete(block, 0); }
    static void __fastcall operator delete[](void* block) { operator delete[](block, 0); }
#else
    static void __fastcall operator delete[](void* p);                                    // ??_V..@SIXPAX@Z (FableWin)
#endif
#ifdef FABLE_RETAIL_PATCH_CLEAR_PASS33
    void Clear();
#endif
    void RenderForeground();
    void RenderForegroundWater();
    CEngineLandscapePatch();                                                              // 0x00BF3A10
    virtual ~CEngineLandscapePatch();
    void Initialise(CEngineLandscapeMap* map, long x, long y);                            // 0x00BF3700
    void LoadHeader(CMemoryDataInputStream& stream);                                      // 0x00BF3A90
    LS_LOADING_STATUS UpdateForeground(CCountedPointer<CBankFileAsyncEntry> async_entry); // 0x00BF4220
    // Ego_r.pdb / FableWin.pdb ?GetFileHeaderSize@CEngineLandscapePatch@@SIJXZ (static fastcall; expanded in retail: the 36-byte CFileHeader).
    struct CFileHeader {
        long FilePos;
        long DataSize;
        C3DBoundingBox BoundingBox;
        bool ForegroundNeeded;
    };
    static long __fastcall GetFileHeaderSize() { return sizeof(CFileHeader); }
private:
#ifdef FABLE_RETAIL_CENGINELANDSCAPEPATCH_RENDER_FOREGROUND_PASS32
    // FableWin 02DF94E0 calls the camera's one-argument box clipper.
    bool ClipPatch() { return NEngineInternal::GPCamera->ClipWorldSpaceBoundingBox(BoundingBox); }
#else
    bool ClipPatch();
#endif
    static long MappingDirectionToUVLocalisationTableIndexForU[];   // 0x0139C590
    static long MappingDirectionToUVLocalisationTableIndexForV[];   // 0x0139C5A4
    static C3DVector PositionToTextureUVTransformU[];          // 0x0139C5D8
    static C3DVector PositionToTextureUVTransformV[];          // 0x0139C614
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
FABLE_STATIC_ASSERT_AT(84, sizeof(CEngineLandscapePatch) == 72);
// Ego_r.pdb CEngineTexturePalette (retail 24 bytes: the CArray is 12).
class CEngineTexturePalette {
public:
    CGraphicDataBank* Bank;
#ifdef FABLE_RETAIL_CENGINETEXTUREPALETTE_LOAD
    // Opt-in (rows 0x00BF9290, 0x00BF97A0): the entry record of Ego_r.pdb (a struct in the mangled names, 8 bytes) and
    // ?Load@CEngineTexturePalette@@QAEXAAVCDataInputStream@@@Z (all three PDBs). The includer provides CCharString. No layout change.
    struct CPaletteEntry {
        unsigned long Index;                                                // +0x00
        CCharString Name;                                                   // +0x04
    };
    void Load(class CDataInputStream& stream);                              // 0x00BF9290
#else
    class CPaletteEntry;
#endif
    CArray<CPaletteEntry> Palette;                                          // CArray<CEngineTexturePalette::CPaletteEntry>
    unsigned long DefaultIndex;
    bool RetailVersion;
#ifdef FABLE_RETAIL_CENGINELANDSCAPEMAP_CTOR
    // Opt-in (row 0x00BDD2F0): the constructor ??0CEngineTexturePalette@@QAE@PBVCGraphicDataBank@@_NK@Z (all three PDBs). Declaration only: no layout change.
    CEngineTexturePalette(const CGraphicDataBank* bank, bool retail_version, unsigned long default_index);   // 0x00BF90A0
#endif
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
#ifdef FABLE_RETAIL_CENGINELANDSCAPEMAP_CTOR
    // Opt-in (row 0x00BDD2F0): ??0CEngineLandscapeMap@@QAE@PBVCEngineMap@@J@Z (all three PDBs). Declaration only: no layout change.
    CEngineLandscapeMap(const CEngineMap* map, long creation_flags);         // 0x00BDD2F0
#endif
#ifdef FABLE_RETAIL_MAP_VISIBILITY_PASS33
    void OnMapVisibilityChanged(bool visible);
#endif
    virtual ~CEngineLandscapeMap();
#ifdef FABLE_RETAIL_LANDSCAPE_LOAD_SCENE_PASS33
    LS_LOADING_STATUS UpdateBackgroundLOD(class CLandscapeGPUUpdateQueue&, double, bool);
    void UpdateBackgroundTesselation();
#endif
    LS_LOADING_STATUS UpdateForeground();
    const CEngineMap* PeekEngineMap() const { return Map; }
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
    CRGBColour DebugColour;
    struct CMapDebugOverlay {
        CRGBColour* Cols;
        bool CellBased;
    } DebugOverlay;
    CEngineLandscapeLODMap* LODMap;
    CLandscapeBackgroundDynamicBuildTemplate* BackgroundBuildTemplate;
#ifdef FABLE_RETAIL_CENGINELANDSCAPEMAP_SELFROWS_PL_R1_1
    // autoport opt-in (add-only, off by default): retail declarations this header lacks (Ego_r.pdb / FableWin.pdb spellings).
    // row 0x00BDC060: ?RenderBackground@CEngineLandscapeMap@@QAEXXZ
public:
    void RenderBackground();
#endif
#ifdef FABLE_RETAIL_CENGINELANDSCAPEMAP_CLOSESTATICMAP
    // Retail opt-in (CX1c, row 0x00BDC4F0; add-only): Ego_r.pdb / FableWin.pdb ?Clear@CEngineLandscapeMap@@QAEXXZ (0x00BDC450) and
    // ?CloseStaticMap@CEngineLandscapeMap@@QAEXXZ (0x00BDC4F0).
public:
    void Clear();
    void CloseStaticMap();
#endif
};
FABLE_STATIC_ASSERT_AT(138, offsetof(CEngineLandscapeMap, MapFileEntry) == 0x18);
FABLE_STATIC_ASSERT_AT(139, offsetof(CEngineLandscapeMap, MapFileHeader) == 0x24);
FABLE_STATIC_ASSERT_AT(140, offsetof(CEngineLandscapeMap, LoadingPatches) == 0x38);
FABLE_STATIC_ASSERT_AT(141, offsetof(CEngineLandscapeMap, MemoryFreeingLocked) == 0x5C);
FABLE_STATIC_ASSERT_AT(142, offsetof(CEngineLandscapeMap, IsDynamic) == 0x5D);


#endif
