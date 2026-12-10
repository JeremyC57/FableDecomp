// CLocalDetailCacheMap::CQuadTreeElement::LoadHeader(CDataInputStream&) -- read the 44-byte quad-tree element file header and copy its map rectangle, file-block location, fade distance, primitive mask and bounding sphere
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BDE290, length 247 bytes, `ret 4`.
// Leaf: ?LoadHeader@CQuadTreeElement@CLocalDetailCacheMap@@QAEXAAVCDataInputStream@@@Z
// Name (FIX1 r5): the parameter is CDataInputStream& in Ego_r.pdb 0x00A8FDF0 and FableWin.pdb 0x02E38960 (was CMemoryDataInputStream&).
// Callees: the inlined CDataInputStream::Read (64-bit position range check, direct copy while the source chunk has room, else
// CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0).
// Layout: Ego_r.pdb CLocalDetailCacheMap::CQuadTreeElement (engine/CLocalDetailCacheMap.h, FABLE_RETAIL_CLOCALDETAILCACHEMAP_SUBOBJECTS)
// and its nested CFileHeader (FABLE_RETAIL_CLOCALDETAILCACHEMAP_QUADTREE_FILEHEADER): a header local whose bounding sphere constructor
// zeroes its four floats, the inline Read, then member-wise copies in source order (the four shorts, the file-block trio, fade/mask,
// then the sphere through its implicit assignment).
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_SUBOBJECTS
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_QUADTREE_FILEHEADER
#include "stlport/fable_containers.h"
#include "engine/CDataInputStream.h"
#include "engine/CLocalDetailCacheMap.h"

void CLocalDetailCacheMap::CQuadTreeElement::LoadHeader(CDataInputStream& stream)
{
    CFileHeader header;
    stream.Read(&header, sizeof(header));
    MapX = header.MapX;
    MapY = header.MapY;
    Width = header.Width;
    Height = header.Height;
    FileBlockPos = header.FileBlockPos;
    FileBlockSize = header.FileBlockSize;
    OffsetIntoFileBlock = header.OffsetIntoFileBlock;
    MaxFadeDistance = header.MaxFadeDistance;
    PrimitiveTypeMask = header.PrimitiveTypeMask;
    BoundingSphere = header.BoundingSphere;
}
