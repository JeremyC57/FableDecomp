// CEngineLocalDetailGenerator::CreateMap(CEngineMap* map) -- when the map has no local-detail cache map yet, allocate and construct one (0x70 bytes) for it
// Leaf: ?CreateMap@CEngineLocalDetailGenerator@@QAEXPAVCEngineMap@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B59800, length 64 bytes.
// Name: as in the PDB name sets.
// Callees: operator new @ 0x00BFEA1A (non-throwing: the null result is kept as a null map), CLocalDetailCacheMap::CLocalDetailCacheMap(CEngineMap*)
// @ 0x00BDEFC0. Shape: `test [esi+4] ; jne` around the allocation, the null path stores the zero register,
// the constructed path stores eax; `this` is unused (`ret 4`, esi holds the map).
class CEngineMap;
class CLocalDetailCacheMap { public:               // 0x70 bytes
    unsigned char _body[0x70];
    CLocalDetailCacheMap(CEngineMap* map);         // 0x00BDEFC0
};

class CEngineMap { public:
    void*                 LandscapeMap;            // +0x00
    CLocalDetailCacheMap* LocalDetailCacheMap;     // +0x04
};

class CEngineLocalDetailGenerator { public:
    void CreateMap(CEngineMap* map);
};

void CEngineLocalDetailGenerator::CreateMap(CEngineMap* map)
{
    if (!map->LocalDetailCacheMap)
        map->LocalDetailCacheMap = new class CLocalDetailCacheMap(map);
}
