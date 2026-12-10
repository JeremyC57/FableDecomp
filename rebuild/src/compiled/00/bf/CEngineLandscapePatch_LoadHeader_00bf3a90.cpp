// Row 0x00BF3A90 CEngineLandscapePatch::LoadHeader (retail leaf ?LoadHeader@CEngineLandscapePatch@@QAEXAAVCMemoryDataInputStream@@@Z,
// Ego_r.pdb and FableWin.pdb; FableWin 0x02DFB9F0, locals this, stream, header).
// Leaf: ?LoadHeader@CEngineLandscapePatch@@QAEXAAVCMemoryDataInputStream@@@Z
// CEngineLandscapePatch has no shared header outside _quarantine/, so under ruling RN-FIX1-1 option (a) it is modelled here with
// the Ego_r layout (ghidra_out/struct_layouts_egor.tsv, sizeof 72). CEngineLandscapePatch::CFileHeader is Ego_r type 0x5CD92
// (FilePos 0, DataSize 4, BoundingBox 8, ForegroundNeeded 0x20, sizeof 36; both constructors compiler-generated, the default one because C3DBoundingBox has a constructor). The header is read
// with the inline CDataInputStream::Read (one 36-byte chunk copy, else ReadWithSrcChunkOverflow 0x00993CA0).
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#include "engine/CMovableResource.h"
#include "engine/C3DBoundingBox.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CCountedPointer.h"

class CEngineLandscapeMap;
class CLandscapeLayerMesh;
class CWaterPatchMesh;
class CBankFileAsyncData;
class CEngineLandscapePatch : public CMovableResource {
public:
    struct CFileHeader {
        long FilePos;
        long DataSize;
        C3DBoundingBox BoundingBox;
        bool ForegroundNeeded;
    };
    void LoadHeader(CMemoryDataInputStream& stream);                    // 0x00BF3A90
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
FABLE_STATIC_ASSERT(sizeof(CEngineLandscapePatch::CFileHeader) == 36);
FABLE_STATIC_ASSERT(offsetof(CEngineLandscapePatch::CFileHeader, BoundingBox) == 8);
FABLE_STATIC_ASSERT(offsetof(CEngineLandscapePatch::CFileHeader, ForegroundNeeded) == 0x20);
FABLE_STATIC_ASSERT(sizeof(CEngineLandscapePatch) == 72);
FABLE_STATIC_ASSERT(offsetof(CEngineLandscapePatch, Map) == 4);
FABLE_STATIC_ASSERT(offsetof(CEngineLandscapePatch, WaterPatch) == 20);
FABLE_STATIC_ASSERT(offsetof(CEngineLandscapePatch, FilePos) == 24);
FABLE_STATIC_ASSERT(offsetof(CEngineLandscapePatch, BoundingBox) == 32);
FABLE_STATIC_ASSERT(offsetof(CEngineLandscapePatch, MapX) == 56);
FABLE_STATIC_ASSERT(offsetof(CEngineLandscapePatch, LoadingPatch) == 64);

void CEngineLandscapePatch::LoadHeader(CMemoryDataInputStream& stream)
{
    CFileHeader header;
    header.FilePos = 0;
    header.DataSize = 0;
    header.ForegroundNeeded = false;
    stream.Read(&header, sizeof(header));
    FileDataSize = header.DataSize;
    FilePos = header.FilePos;
    BoundingBox = header.BoundingBox;
    ForegroundNeeded = header.ForegroundNeeded;
}
