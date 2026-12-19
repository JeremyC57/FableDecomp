// CLocalDetailCacheMap::CloseStaticMap() -- reset the quad tree (Clear with the file-block manager), then forget the manager
// Leaf: ?CloseStaticMap@CLocalDetailCacheMap@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BDDD50, thiscall.
// Identity: Ego_r.pdb (0x00A8F380) and FableWin.pdb (0x02E3B2E0) ?CloseStaticMap@CLocalDetailCacheMap@@QAEXXZ; its caller
//   CEngineMap::CloseStaticMap (0x00B3EF40) already binds that spelling.
// Callees: CLocalDetailCacheMap::CQuadTreeElement::Clear(CEngineStaticMapFileBlockManager*) @ 0x00BDDC00 on QuadTree (+0x0c).
// Layout: engine/CLocalDetailCacheMap.h (FileBlockManager +0x04, QuadTree +0x0c).
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_SUBOBJECTS
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_LOADSTATICCONTENTS
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_CLEARCACHE
#define FABLE_RETAIL_CENGINESTATICMAPFILEBLOCKMANAGER_RELEASEREQUEST
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CLocalDetailCacheMap.h"
#include "engine/CEngineStaticMapFileBlockManager.h"

void CLocalDetailCacheMap::CloseStaticMap()
{
    QuadTree.Clear(FileBlockManager);
    FileBlockManager = 0;
}
