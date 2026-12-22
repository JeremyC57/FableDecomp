// Leaf: ?GetMap@C3DMeshFileMaterialChunk@@QBE?AV?$CCountedPointer@$$CBVC3DMeshFileMapChunk@@@@W4EMaterialMapType@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK
#define FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK_METHODS
#define FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK_GETMAP
#define FABLE_RETAIL_C3DMESHFILEMAPCHUNK_METHODS
#define FABLE_RETAIL_C3DMESHFILEMAPCHUNK_STATICCHUNKTYPE
#define FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK_FINDMAP_BODY
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK_FINDNEXT_CONST
#include "engine/C3DMeshFileMapChunk.h"
#include "engine/C3DMeshFileMaterialChunk.h"

CCountedPointer<const C3DMeshFileMapChunk> C3DMeshFileMaterialChunk::GetMap(EMaterialMapType type) const
{
    CCountedPointer<const C3DMeshFileMapChunk> map = FindFirstMap();
    while (map.Data && map->GetType() != type)
        map = FindNextMap(map);
    if (map.Data)
        return map;
    return CCountedPointer<const C3DMeshFileMapChunk>();
}
