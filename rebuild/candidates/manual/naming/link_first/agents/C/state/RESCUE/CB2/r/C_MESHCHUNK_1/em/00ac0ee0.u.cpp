// C3DMeshFileMaterialChunk::FindFirstMap() -- the first "MMAP" child as a counted pointer, null when there is none
// Leaf: ?FindFirstMap@C3DMeshFileMaterialChunk@@QAE?AV?$CCountedPointer@VC3DMeshFileMapChunk@@@@XZ
// Retail: Fable.exe @ 0x00AC0CE0; lib_3d_mesh_file_material.cpp lines 287 to 291 (FableWin.pdb).
// This file holds 6 functions of lib_3d_mesh_file_material.cpp in the order of their source lines:
//   0x00AC1020 lines 243 to 254 C3DMeshFileMaterialChunk::GetMap(type)
//   0x00AC1160 lines 260 to 271 C3DMeshFileMaterialChunk::GetMap(type) const
//   0x00AC0CE0 lines 287 to 291 C3DMeshFileMaterialChunk::FindFirstMap()
//   0x00AC0D70 lines 297 to 301 C3DMeshFileMaterialChunk::FindNextMap(previous)
//   0x00AC0E50 lines 307 to 311 C3DMeshFileMaterialChunk::FindFirstMap() const
//   0x00AC0EE0 lines 317 to 321 C3DMeshFileMaterialChunk::FindNextMap(previous) const
// The four finders stand below both GetMap functions, which call them.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK_FINDNEXT_CONST
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK_FINDNEXTSUBCHUNKOFTYPE
#define FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK
#define FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK_METHODS
#define FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK_GETMAP
#define FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK_FINDMAP
#define FABLE_RETAIL_C3DMESHFILEMAPCHUNK_METHODS
#define FABLE_RETAIL_C3DMESHFILEMAPCHUNK_STATICCHUNKTYPE
#include "engine/C3DMeshFileMapChunk.h"
#include "engine/C3DMeshFileMaterialChunk.h"

CCountedPointer<C3DMeshFileMapChunk> C3DMeshFileMaterialChunk::GetMap(EMaterialMapType type)
{
    CCountedPointer<C3DMeshFileMapChunk> map = FindFirstMap();
    while (map.Data && map->GetType() != type)
        map = FindNextMap(map);
    if (map.Data)
        return map;
    return CCountedPointer<C3DMeshFileMapChunk>();
}

CCountedPointer<const C3DMeshFileMapChunk> C3DMeshFileMaterialChunk::GetMap(EMaterialMapType type) const
{
    CCountedPointer<const C3DMeshFileMapChunk> map = FindFirstMap();
    while (map.Data && map->GetType() != type)
        map = FindNextMap(map);
    if (map.Data)
        return map;
    return CCountedPointer<const C3DMeshFileMapChunk>();
}

CCountedPointer<C3DMeshFileMapChunk> C3DMeshFileMaterialChunk::FindFirstMap()
{
    CCountedPointer<C3DMeshFileMapChunk> chunk;
    chunk.SetStaticCast(FindFirstSubChunkOfType(C3DMeshFileMapChunk::GetStaticChunkType()));
    return chunk;
}

CCountedPointer<C3DMeshFileMapChunk> C3DMeshFileMaterialChunk::FindNextMap(const CCountedPointer<const C3DMeshFileMapChunk>& previous)
{
    CCountedPointer<C3DMeshFileMapChunk> chunk;
    chunk.SetStaticCast(FindNextSubChunkOfType(previous));
    return chunk;
}

CCountedPointer<const C3DMeshFileMapChunk> C3DMeshFileMaterialChunk::FindFirstMap() const
{
    CCountedPointer<const C3DMeshFileMapChunk> chunk;
    chunk.SetStaticCast(FindFirstSubChunkOfType(C3DMeshFileMapChunk::GetStaticChunkType()));
    return chunk;
}

CCountedPointer<const C3DMeshFileMapChunk> C3DMeshFileMaterialChunk::FindNextMap(const CCountedPointer<const C3DMeshFileMapChunk>& previous) const
{
    CCountedPointer<const C3DMeshFileMapChunk> chunk(previous); return chunk;
    chunk.SetStaticCast(FindNextSubChunkOfType(previous));
    return chunk;
}
