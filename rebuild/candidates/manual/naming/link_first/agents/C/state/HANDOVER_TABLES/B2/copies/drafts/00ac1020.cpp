// C3DMeshFileMaterialChunk::GetMap(EMaterialMapType) -- find the requested MMAP child by its map type (non-const overload)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AC1020, 310 bytes (`ret 8`: hidden CCountedPointer result + type).
// Ego_r.pdb: ?GetMap@C3DMeshFileMaterialChunk@@QAE?AV?$CCountedPointer@VC3DMeshFileMapChunk@@@@W4EMaterialMapType@@@Z.
// Callees: C3DMeshFileMaterialChunk::FindFirstMap() 0x00AC0CE0 and FindNextMap(const CCountedPointer<const
// C3DMeshFileMapChunk>&) 0x00AC0D70 (manifest "C3DMeshFileSubMeshChunk::FindFirstBone/FindNextBone" are propagated),
// operator delete 0x00BFE9BC (count blocks). The two finders are the previous functions of this TU: they stand above
// with the text of their own rows, and VC7.1 keeps the calls (declared only, GetMap itself comes out at 388 bytes).
// Shape: the landed const GetMap loop (`while (map && map->MapType != type) map = FindNextMap(map);`), here with the
// argument converted to a CCountedPointer<const ...> temporary (add-ref copy) and the counted pointer's zeroing dtor.
// Layout: C3DMeshFileMapChunk MapType +0x2c (retail compare).
// Leaf: ?GetMap@C3DMeshFileMaterialChunk@@QAE?AV?$CCountedPointer@VC3DMeshFileMapChunk@@@@W4EMaterialMapType@@@Z
void __cdecl operator delete(void* p);                  // 0x00BFE9BC
#include "engine/CCountedPointer.h"
class CChunkedFileChunk {
public:
    virtual ~CChunkedFileChunk();
};
class CChunkedFileSuperChunk : public CChunkedFileChunk {
public:
    CCountedPointer<CChunkedFileChunk> FindFirstSubChunkOfType(const char* type);                // 0x00AA80E0
    CCountedPointer<CChunkedFileChunk> FindNextSubChunkOfType(const CCountedPointer<const CChunkedFileChunk>& previous);   // 0x00AA8190
};
enum EMaterialMapType { MAP_DIFFUSE = 0, MAP_BUMP = 1, MAP_REFLECTION = 2, MAP_ILLUMINATION = 3 };
class C3DMeshFileMapChunk : public CChunkedFileChunk {
public:
    unsigned char    _pad04[0x28];                                                      // +0x04
    EMaterialMapType MapType;                                                           // +0x2C
    static const char* __fastcall GetStaticChunkType() { return "MMAP"; }               // literal @ 0x0129EDD4
};

class C3DMeshFileMaterialChunk : public CChunkedFileSuperChunk { public:
    CCountedPointer<C3DMeshFileMapChunk> FindFirstMap();                                // 0x00AC0CE0
    CCountedPointer<C3DMeshFileMapChunk> FindNextMap(const CCountedPointer<const C3DMeshFileMapChunk>& previous);   // 0x00AC0D70
    CCountedPointer<C3DMeshFileMapChunk> GetMap(EMaterialMapType type);
};

inline CCountedPointer<C3DMeshFileMapChunk> C3DMeshFileMaterialChunk::FindFirstMap()
{
    CCountedPointer<C3DMeshFileMapChunk> chunk;
    chunk.SetStaticCast(FindFirstSubChunkOfType(C3DMeshFileMapChunk::GetStaticChunkType()));
    return chunk;
}

inline CCountedPointer<C3DMeshFileMapChunk> C3DMeshFileMaterialChunk::FindNextMap(const CCountedPointer<const C3DMeshFileMapChunk>& previous)
{
    CCountedPointer<C3DMeshFileMapChunk> chunk;
    chunk.SetStaticCast(FindNextSubChunkOfType(previous));
    return chunk;
}

CCountedPointer<C3DMeshFileMapChunk> C3DMeshFileMaterialChunk::GetMap(EMaterialMapType type)
{
    CCountedPointer<C3DMeshFileMapChunk> map = FindFirstMap();
    while (map.Data && map->MapType != type)
        map = FindNextMap(map);
    if (map.Data)
        return map;
    return CCountedPointer<C3DMeshFileMapChunk>();
}
