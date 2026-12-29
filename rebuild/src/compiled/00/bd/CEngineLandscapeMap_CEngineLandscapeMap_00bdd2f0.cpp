// CEngineLandscapeMap::CEngineLandscapeMap(const CEngineMap* map, long creationFlags) -- landscape map over an engine map: the texture palette over the engine's graphic bank, the patch grid size from the map's dimensions in 16-unit patches, everything else cleared (the map-file entry is explicitly released empty)
// Leaf: ??0CEngineLandscapeMap@@QAE@PBVCEngineMap@@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BDD2F0, length 169 bytes (ret 8). Vtable 0x012A7D6C (RTTI CEngineLandscapeMap).
// Callees: CEngineTexturePalette::CEngineTexturePalette(const CGraphicDataBank*, bool, unsigned long) 0x00BF90A0 (landed), the
// count block's destroy function (through its +4 pointer) and operator delete 0x00BFE9BC for the inline counted-pointer release.
// Globals: GPResourceManager 0x01436E98 (GraphicBanks[0] +0x954), GPEngineDef 0x01436E20 (InvalidTextureStandin +0x78).
// Layout (retail = PDB; the palette is the 0x18-byte retail CEngineTexturePalette): PatchTree +4, Patches +8,
// PatchGridWidth +0xC, PatchGridHeight +0x10, Map +0x14, MapFileEntry +0x18 (object, count block +0x1C), FileBlockManager +0x20,
// MapFileHeader +0x24 (PatchesFilePointer +0x2C, PatchTreeFileBlockPos +0x30, PatchTreeFileBlockSize +0x34),
// LoadingPatches +0x38, TexturePalette +0x40, CreationFlags +0x58, MemoryFreeingLocked +0x5C, IsDynamic +0x5D,
// PatchTreeBaseLoading +0x5E.
// Shape: one zero register (ebx) for every clear; the width is an unsigned shift of the map's field, the height a signed divide
// (`cdq ; and edx,0Fh ; add ; sar`) of the Y of a local C2DCoordI {width, height} (the pair hides the zero-extension's range
// from VC7.1, so it cannot fold the divide to `shr`); the counted-pointer clear re-reads the block after the decrement and stores the count word before
// the object word.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEMAP
#define FABLE_RETAIL_CENGINEMAP_PEEK
#include "engine/CEngineMap.h"
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_ENTRYDATASIZE
#define FABLE_RETAIL_CBANKFILEASYNCENTRY_WATER
#include "engine/C2DCoordI.h"
#include "engine/CBankFileAsyncEntry.h"      // complete, for CCountedPointer<CBankFileAsyncEntry>::DeleteData 0x009D6A60

static inline long MapUnitsToPatches(long units) { return units / 16; }

// 0x01436E98 ?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A; +0x954 is its GraphicBanks[0] (Ego_r.pdb member; the generated
//   layout branch of the header).
#include "engine/CEngineResourceManager.h"
namespace NEngineInternal { extern CEngineResourceManager* GPResourceManager; }   // 0x01436E98
#define FABLE_RETAIL_CENGINEDEF_CLASS
#include "engine/CEngineDef.h"
namespace NEngineInternal { extern const CEngineDef* GPEngineDef; }   // 0x01436E20

#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#define FABLE_RETAIL_CENGINELANDSCAPEMAP_CTOR
#define FABLE_RETAIL_CENGINETEXTUREPALETTE_LOAD   // the entry of the palette, complete
#include "engine/CEngineLandscapeMap.h"

CEngineLandscapeMap::CEngineLandscapeMap(const CEngineMap* map, long creationFlags)
    : TexturePalette(NEngineInternal::GPResourceManager->GraphicBanks[0], false, NEngineInternal::GPEngineDef->InvalidTextureStandin),
      CreationFlags(creationFlags)
{
    Map = const_cast<CEngineMap*>(map);
    C2DCoordI size(map->PeekWidth(), map->PeekHeight());
    PatchGridWidth = map->PeekWidth() >> 4;
    PatchGridHeight = MapUnitsToPatches(size.Y);
    Patches = 0;
    PatchTree = 0;
    PatchTreeBaseLoading = false;
    FileBlockManager = 0;
    MapFileHeader.PatchesFilePointer = 0;
    MapFileHeader.PatchTreeFileBlockPos = 0;
    MapFileHeader.PatchTreeFileBlockSize = 0;
    MapFileEntry.Reset(0);
    IsDynamic = false;
    MemoryFreeingLocked = false;
}
