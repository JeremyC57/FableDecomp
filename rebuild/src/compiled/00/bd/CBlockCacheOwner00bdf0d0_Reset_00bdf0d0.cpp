// CLocalDetailCacheMap::ClearCache() -- clear the quad tree's cache through the file-block manager, then empty the area-update list
// Leaf: ?ClearCache@CLocalDetailCacheMap@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BDF0D0, length 33 bytes (+ int3 padding).
// Identity: Ego_r.pdb (0x00A921E0) and FableWin.pdb (0x02E3B460) ?ClearCache@CLocalDetailCacheMap@@QAEXXZ; the body works on the
//   PDB layout (FileBlockManager +0x04, QuadTree +0x0c, AreaUpdateList +0x58) and calls the element's ClearCache, so it is the
//   map's own ClearCache (the old "CContainmentVolume::SaveBinary" label is propagated and rejected).
// Callees: CLocalDetailCacheMap::CQuadTreeElement::ClearCache(CEngineStaticMapFileBlockManager*) @ 0x00BDDB90 and
//   vector<C2DBoxI>::erase(first, last) @ 0x00515BC0 (out of line; clear() is erase(begin(), end())).
// Layout: engine/CLocalDetailCacheMap.h.
// Shape: no vtable touched; the vector's last is read into edx before first into eax and both are pushed.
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

template<> C2DBoxI* std::vector<C2DBoxI, std::allocator<C2DBoxI> >::erase(C2DBoxI* first, C2DBoxI* last);   // 0x00515BC0, out of line

void CLocalDetailCacheMap::ClearCache()
{
    QuadTree.ClearCache(FileBlockManager);
    AreaUpdateList.clear();
}
