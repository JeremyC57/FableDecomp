// public: void __thiscall CEngineLocalDetailGenerator::CreateMap(CEngineMap *)
// Leaf: ?CreateMap@CEngineLocalDetailGenerator@@QAEXPAVCEngineMap@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B59800, length 64 bytes.
// Callees: operator new @ 0x00BFEA1A (non-throwing: the null result is kept as a null map), the map constructor @ 0x00BDEFC0 (the entry by pointer; the manifest
// label "CProjectileWeapon::CProjectileWeapon" is propagated). Shape: `test [esi+4] ; jne` around the allocation, the null path stores the zero register,
// the constructed path stores eax; `this` is unused (`ret 4`, esi holds the entry).
// Name: as in the PDB name sets; the class is the one of the shared header.

void* __cdecl operator new(unsigned int size);     // 0x00BFEA1A
#define FABLE_RETAIL_CENGINEMAP_SETLOCALDETAILCACHEMAP_ONE
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_CLOCALDETAILCACHEMAP_ONE
#include "engine/CEngineMap.h"
#include "engine/CLocalDetailCacheMap.h"
class CEngineLocalDetailGenerator { public:
    void CreateMap(CEngineMap* map);
};

void CEngineLocalDetailGenerator::CreateMap(CEngineMap* map)
{
    if (!map->GetLocalDetailCacheMap())
        map->SetLocalDetailCacheMap(new CLocalDetailCacheMap(map));
}
