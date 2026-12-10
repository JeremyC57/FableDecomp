// CLandscapeBackgroundTreeNode::LoadHeader(CDataInputStream& stream) -- reads a background tree node's header: the map rectangle
// (MapX, MapY, Width, Height as UWORDs), the band range (FirstBand, FirstNonSplitBand, LastBand as UBYTEs), the node's file block
// (FileBlockPos, FileBlockSize, OffsetIntoFileBlock as SLONGs), the bounding box as six floats (min x, y, z then max x, y, z), and,
// when the node has a split band (FirstNonSplitBand < 8), for each band FirstNonSplitBand..LastBand its optimized band remap (UBYTE)
// and file block (three SLONGs); then marks HasSubPatchLoadInfo
// Leaf: ?LoadHeader@CLandscapeBackgroundTreeNode@@QAEXAAVCDataInputStream@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BF7400, 1929 bytes (`ret 4`, three exits).
// Names: self Ego_r.pdb 00a3edd0 / FableWin.pdb 02de0670; parameter `stream` and locals bb0x, bb0y, bb0z, bb1x, bb1y, bb1z, n from
//   FableWin.pdb (S_BPREL32 under the S_GPROC32); members from Ego_r.pdb CLandscapeBackgroundTreeNode (engine/CLandscapeBackgroundTreeNode.h).
// FableWin debug body 02de0670 gives the statement order (its asserts, which read the engine map's width / height through
//   PeekEngineMap, are compiled out in retail): ReadUWORD x4, ReadUBYTE x3, ReadSLONG x3, ReadFloat x6 into bb0x, bb0y, bb0z, bb1x,
//   bb1y, bb1z, BoundingBox.SetMinMax(C3DVector(bb0x, bb0y, bb0z), C3DVector(bb1x, bb1y, bb1z)), the band loop through GetLodBandInfo(n)
//   (one call per member store), HasSubPatchLoadInfo = true. Retail expands every read (CDataInputStream::Read inline, the chunk
//   overflow slow path 0x00993CA0 out of line), SetMinMax and GetLodBandInfo.
// Callees: CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0 (inside the inline reads).
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGBOX_SETMINMAX
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_PASS22_ISPATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_PASS22
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_UPDATEBACKGROUNDLOD
#include "engine/CLandscapeBackgroundTreeNode.h"
#include "engine/CDataInputStream.h"

void CLandscapeBackgroundTreeNode::LoadHeader(CDataInputStream& stream)
{
    MapX = stream.ReadUWORD();
    MapY = stream.ReadUWORD();
    Width = stream.ReadUWORD();
    Height = stream.ReadUWORD();
    FirstBand = stream.ReadUBYTE();
    FirstNonSplitBand = stream.ReadUBYTE();
    LastBand = stream.ReadUBYTE();
    FileBlockPos = stream.ReadSLONG();
    FileBlockSize = stream.ReadSLONG();
    OffsetIntoFileBlock = stream.ReadSLONG();
    float bb0x = stream.ReadFloat();
    float bb0y = stream.ReadFloat();
    float bb0z = stream.ReadFloat();
    float bb1x = stream.ReadFloat();
    float bb1y = stream.ReadFloat();
    float bb1z = stream.ReadFloat();
    BoundingBox.SetMinMax(C3DVector(bb0x, bb0y, bb0z), C3DVector(bb1x, bb1y, bb1z));
    if (FirstNonSplitBand < 8) {
        for (long n = FirstNonSplitBand; n <= LastBand; n++) {
            GetLodBandInfo(n).OptimizedBandRemap = stream.ReadUBYTE();
            GetLodBandInfo(n).FileBlockPos = stream.ReadSLONG();
            GetLodBandInfo(n).FileBlockSize = stream.ReadSLONG();
            GetLodBandInfo(n).OffsetIntoFileBlock = stream.ReadSLONG();
        }
    }
    HasSubPatchLoadInfo = true;
}
