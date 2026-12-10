// CLocalDetailCacheMap::OpenStaticMap(CEngineStaticMapFileBlockManager*,CDataInputStream&) -- read the static map file header, seek to its data and load the quad-tree header and the collection type palette
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BDF010, 186 bytes, thiscall, /GS (CFileHeader holds the Pad[3] array).
// Leaf: ?OpenStaticMap@CLocalDetailCacheMap@@QAEXPAVCEngineStaticMapFileBlockManager@@AAVCDataInputStream@@@Z
// Flags: /GS
// Names: Ego_r.pdb CLocalDetailCacheMap::CFileHeader (DataFilePos, DataSize, HasQuadTree, Pad), QuadTree +0x0C,
// CollectionTypePalette +0x64; callees ?LoadHeader@CQuadTreeElement@CLocalDetailCacheMap@@ (0x00BDE290) and
// ?Load@CObjectTypeCollectionPalette@CLocalDetailCacheMap@@ (0x00BDEDD0); stream.Read is the inline chunk copy
// (CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0), SetPosition is vtable slot 1.
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_OPENSTATICMAP
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_SUBOBJECTS
#include "stlport/fable_containers.h"
#include "engine/CDataInputStream.h"
#include "engine/CLocalDetailCacheMap.h"

void CLocalDetailCacheMap::OpenStaticMap(CEngineStaticMapFileBlockManager* block_manager, CDataInputStream& stream)
{
    FileBlockManager = block_manager;
    CFileHeader header;
    header.DataSize = 0;
    header.DataFilePos = 0;
    header.HasQuadTree = false;
    stream.Read(&header, sizeof(header));
    stream.SetPosition(header.DataFilePos);
    QuadTree.LoadHeader(stream);
    CollectionTypePalette.Load(stream);
}
