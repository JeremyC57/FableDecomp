// CEngineResourceManager::AllocatePools(bool allocateAll, const CEngineMemoryInit& sizes) -- when asked, create and size the three named texture/vertex memory pools and the four device budgets from the KB sizes; always create the 4 MB general pool and its allocator
// Leaf: ?AllocatePools@CEngineResourceManager@@AAEX_NABVCEngineMemoryInit@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B3B240, length 608 bytes, `ret 8`.
// Callees: operator new 0x00BFEA1A, CMovableResourceMemoryPool ctor 0x00A62E20 / Initialise 0x00A02570, CCountedPointer<CMovableResourceMemoryPool>::Reset
//   0x00B3E4A0, CCharString(const char*, long) 0x0099EBF0 / operator= 0x0099EFB0 / dtor 0x0099EAE0, device budget setter 0x009FC520,
//   allocator ctor 0x009D5EB0 + Reset 0x00B3E510.
// Layout: local model.
// Retail-asm: 0x00B3B25C `fstp [esp+14h] ; fld [esp+14h] ; fistp dword ptr [esp+18h]` -- the engine's inline-assembly ROUND helper (the product is stored to the helper's by-value copy and reloaded for a bare dword fistp; VC7.1 C++ `(long)x` calls __ftol2 and /QIfist emits `fistp qword` without the reload).
// Helper (2026-11-03 asm twins): the retail inline-asm block is the shared engine/GFFloatToLongNear.h (two-path: the byte-matching asm, and a FABLE_PORTABLE C++ twin); this row carries no asm of its own.
// the engine's inline-assembly float-to-long helper, expanded in place (VC7.1 homes the by-value parameter in a frame
// word, often a dead argument slot, and reloads it for the bare dword fistp)
#include "engine/GFFloatToLongNear.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_DECL_ONLY
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_DEFRAG
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_INITIALISE
#define FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL
#include "fable_string.h"
#include "engine/CMovableResourceMemoryPool.h"
#include "engine/CFailedAllocationHandler.h"
#include "engine/CEngineMemoryInit.h"
#include "engine/CCountedPointer.h"

class CLoadingMemoryFailureHandler : public CFailedAllocationHandler { public:
    unsigned char _pad[0x24];
    CLoadingMemoryFailureHandler();                    // 0x009D5EB0
    virtual bool HandleFailedAllocation(unsigned long);
};
struct CResourceList { void SetMaximumMemory(unsigned long bytes); };   // 0x009FC520 (MaximumMemory +0x28; Ego_r CResourceList)
struct CRenderDeviceBudgets {
    unsigned char _pad000[0x174];
    CResourceList TextureBudget;
    unsigned char _pad175[0x1f0 - 0x175];
    CResourceList VertexBudget;
    unsigned char _pad1f1[0x26c - 0x1f1];
    CResourceList StaticBudget;
    unsigned char _pad26d[0x2e8 - 0x26d];
    CResourceList DynamicBudget;
};
class CEngineResourceManager { public:
    unsigned char         _pad000[0x1c];
    CRenderDeviceBudgets* Budgets;                                    // +0x01c
    unsigned char         _pad020[0x8e0 - 0x20];
    CCountedPointer<CMovableResourceMemoryPool>   GeneralPool;        // +0x8e0
    CCountedPointer<CLoadingMemoryFailureHandler> GeneralAllocator;   // +0x8e8
    CCountedPointer<CMovableResourceMemoryPool>   StaticPool;         // +0x8f0
    CCountedPointer<CMovableResourceMemoryPool>   IndexPool;          // +0x8f8
    CCountedPointer<CMovableResourceMemoryPool>   ScratchPool;        // +0x900
private:
    void AllocatePools(bool allocateAll, const CEngineMemoryInit& sizes);
};

void CEngineResourceManager::AllocatePools(bool allocateAll, const CEngineMemoryInit& sizes)
{
    if (allocateAll) {
        float scaled = sizes.MeshPoolSize * sizes.MeshPhysicalMemoryRatio;
        long kept = GFFloatToLongNear(scaled);
        long scratchBytes = (sizes.MeshPoolSize - kept) << 10;
        ScratchPool.Reset(new CMovableResourceMemoryPool());
        ScratchPool->Initialise(scratchBytes, false, 0);
        {
            CCharString name("Mesh Data");
            ScratchPool->Name = name;
        }
        StaticPool.Reset(new CMovableResourceMemoryPool());
        {
            CCharString name("Animations");
            StaticPool->Name = name;
        }
        StaticPool->Initialise(sizes.AnimationPoolSize << 10, false, 0);
        IndexPool.Reset(new CMovableResourceMemoryPool());
        {
            CCharString name("Cloth");
            IndexPool->Name = name;
        }
        IndexPool->Initialise(sizes.ClothPoolSize << 10, false, 0);
        Budgets->TextureBudget.SetMaximumMemory(sizes.MeshPoolSize << 10);
        Budgets->VertexBudget.SetMaximumMemory(sizes.MeshStatsPoolSize << 10);
        Budgets->StaticBudget.SetMaximumMemory(sizes.AnimationPoolSize << 10);
        Budgets->DynamicBudget.SetMaximumMemory(sizes.PhysicsMeshPoolSize << 10);
    }
    GeneralPool.Reset(new CMovableResourceMemoryPool());
    GeneralPool->Initialise(0x400000, true, 0);
    {
        CCharString name("Loading Buffer");
        GeneralPool->Name = name;
    }
    GeneralPool->MaxFreeSizeBeforeDefrag = 0x20000;
    GeneralAllocator.Reset(new CLoadingMemoryFailureHandler());
    GeneralPool->FailureHandler = GeneralAllocator.Get();
}
