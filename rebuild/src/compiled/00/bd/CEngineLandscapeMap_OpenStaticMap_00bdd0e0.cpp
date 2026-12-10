// CEngineLandscapeMap::OpenStaticMap(CEngineStaticMapFileBlockManager* block_manager, CDataInputStream& stream) -- keep the static map's
// file-block manager, read the map file header, share the manager's bank file entry, then load the texture palette from its file position
// (a zeroed scratch array of TexturePaletteSize bytes lives across the load).
// Leaf: ?OpenStaticMap@CEngineLandscapeMap@@QAEXPAVCEngineStaticMapFileBlockManager@@AAVCDataInputStream@@@Z
//   (Ego_r.pdb 0x009B7020, FableWin.pdb 0x02CC7450). Retail 0x00BDD0E0, 290 bytes, `ret 8`.
// FIX5 (2026-12-10) re-author. CEngineLandscapeMap has no shared header outside _quarantine/, so under ruling RN-FIX1-1 option (a) it is
// modelled here with the Ego_r.pdb leading members (ghidra_out/struct_layouts_egor.tsv: vptr, PatchTree +4, Patches +8, PatchGridWidth +0xC,
// PatchGridHeight +0x10, Map +0x14, MapFileEntry +0x18, FileBlockManager +0x20, MapFileHeader +0x24 (CMapFileHeader, 20 bytes),
// LoadingPatches +0x38, TexturePalette +0x40); the members after the palette are not modelled. The block manager is the shared
// engine/CEngineStaticMapFileBlockManager.h class (T3 nf491: the old candidates stub typed it CEngineStaticMapFileBlockManagerRef).
// Statement order from FableWin.pdb 0x02CC7450: FileBlockManager = block_manager; stream.Read(&MapFileHeader, 20);
// MapFileEntry = block_manager->GetAsyncBankEntry(); CArray<unsigned char> (TexturePaletteSize) (FableWin ??0?$CArray@E@@QAE@I@Z);
// stream.SetPosition(TexturePaletteFilePointer) (virtual, slot 1); TexturePalette.Load(stream) (0x00BF9290).
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CENGINESTATICMAPFILEBLOCKMANAGER_GETASYNCBANKENTRY
#include "stlport/fable_containers.h"
#include "engine/CDataInputStream.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_CARRAY
#include "engine/CArray.h"
#include "engine/CEngineStaticMapFileBlockManager.h"

class CLandscapeBackgroundTreeNode;
class CEngineLandscapePatch;
class CEngineMap;
class CGraphicDataBank;
class CBankFileAsyncEntry;
class CBankFileAsyncData;
// Ego_r.pdb CEngineTexturePalette (Bank +0, Palette +4 CArray<CPaletteEntry> (12 bytes in retail STLport), DefaultIndex, RetailVersion).
class CEngineTexturePalette {
public:
    void Load(CDataInputStream& stream);                                 // 0x00BF9290 ?Load@CEngineTexturePalette@@QAEXAAVCDataInputStream@@@Z
    CGraphicDataBank* Bank;
    unsigned char Palette[0xc];                                          // CArray<CEngineTexturePalette::CPaletteEntry>
    unsigned long DefaultIndex;
    bool RetailVersion;
};
class CEngineLandscapeMap {
public:
    // Ego_r.pdb CMapFileHeader (20 bytes).
    struct CMapFileHeader {
        long TexturePaletteFilePointer;
        long TexturePaletteSize;
        long PatchesFilePointer;
        long PatchTreeFileBlockPos;
        long PatchTreeFileBlockSize;
    };
    virtual ~CEngineLandscapeMap();
    void OpenStaticMap(CEngineStaticMapFileBlockManager* block_manager, CDataInputStream& stream);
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
};
FABLE_STATIC_ASSERT(sizeof(CEngineLandscapeMap::CMapFileHeader) == 20);
FABLE_STATIC_ASSERT(offsetof(CEngineLandscapeMap, MapFileEntry) == 0x18);
FABLE_STATIC_ASSERT(offsetof(CEngineLandscapeMap, FileBlockManager) == 0x20);
FABLE_STATIC_ASSERT(offsetof(CEngineLandscapeMap, MapFileHeader) == 0x24);
FABLE_STATIC_ASSERT(offsetof(CEngineLandscapeMap, LoadingPatches) == 0x38);
FABLE_STATIC_ASSERT(offsetof(CEngineLandscapeMap, TexturePalette) == 0x40);

void CEngineLandscapeMap::OpenStaticMap(CEngineStaticMapFileBlockManager* block_manager, CDataInputStream& stream)
{
    FileBlockManager = block_manager;
    stream.Read(&MapFileHeader, sizeof(MapFileHeader));
    MapFileEntry = block_manager->GetAsyncBankEntry();
    CArray<unsigned char> scratch(MapFileHeader.TexturePaletteSize);
    stream.SetPosition(MapFileHeader.TexturePaletteFilePointer);
    TexturePalette.Load(stream);
}
