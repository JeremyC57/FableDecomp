// C3DMeshFileMaterialChunk::GetMap(EMaterialMapType) const -- NF571 header-lane probe (overlay F571-7)
// Leaf: ?GetMap@C3DMeshFileMaterialChunk@@QBE?AV?$CCountedPointer@$$CBVC3DMeshFileMapChunk@@@@W4EMaterialMapType@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK
#define FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK_METHODS
#define FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK_GETMAP
#define FABLE_RETAIL_C3DMESHFILEMAPCHUNK_METHODS
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK_FINDNEXT_CONST
#include "fable_string.h"
#include "engine/CCountedPointer.h"
enum EMaterialMapType { MAP_DIFFUSE=0, MAP_BUMP=1, MAP_REFLECTION=2, MAP_ILLUMINATION=3 };
#include "engine/C3DMeshFileMaterialChunk.h"
#include "engine/C3DMeshFileMapChunk.h"
#pragma auto_inline(off)
CCountedPointer<const C3DMeshFileMapChunk> C3DMeshFileMaterialChunk::FindFirstMap() const
{
    CCountedPointer<const C3DMeshFileMapChunk> chunk;
    chunk.SetStaticCast(FindFirstSubChunkOfType("MMAP"));
    return chunk;
}
CCountedPointer<const C3DMeshFileMapChunk> C3DMeshFileMaterialChunk::FindNextMap(const CCountedPointer<const C3DMeshFileMapChunk>& previous) const
{
    CCountedPointer<const C3DMeshFileMapChunk> chunk;
    chunk.SetStaticCast(FindNextSubChunkOfType(previous));
    return chunk;
}
#pragma auto_inline(on)
CCountedPointer<const C3DMeshFileMapChunk> C3DMeshFileMaterialChunk::GetMap(EMaterialMapType type) const
{
    CCountedPointer<const C3DMeshFileMapChunk> map = FindFirstMap();
    while (map.Data && map->GetType() != type)
        map = FindNextMap(map);
    if (map.Data)
        return map;
    return CCountedPointer<const C3DMeshFileMapChunk>();
}
