// Behaviour test for 0x00A5C700, CSimpleMemoryPool::Free(data). It links the row's object.
// The area in front of the data is marked free and becomes the first of the free areas; a null pointer does nothing.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@FreeArea@12=?Free@CSimpleMemoryPool@@QAEXPAX@Z")
#pragma comment(linker, "/alternatename:?Delete@CIVCountedPointeeBase@@UBEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCIVCountedPointeeBase@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCSimpleMemoryPool@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CBaseClassNonCopyable@@IAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCMemoryBlock@CSimpleMemoryPool@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?AllocateAligned@CMemoryAllocator@@SIPAXKJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?DeallocateAligned@CMemoryAllocator@@SIXPAX@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
void operator delete(void*) { Unexpected(); }
struct Area { unsigned long Size; Area* NextFree; long Status; long Fill; unsigned char Data[16]; };
struct Pool { unsigned char Before[0x14]; Area* FirstFree; unsigned char After[0x18]; };
extern "C" void __fastcall FreeArea(Pool* pool, int, void* data);

int main()
{
    static const int order[3] = { 1, 0, 2 };
    Area areas[3], sameAreas[3]; Pool pool, same;
    std::memset(areas, 0xCD, sizeof areas); std::memset(&pool, 0xCD, sizeof pool);
    pool.FirstFree = 0; same = pool; std::memcpy(sameAreas, areas, sizeof areas);
    FreeArea(&pool, 0, 0);
    if (std::memcmp(&pool, &same, sizeof pool) || std::memcmp(areas, sameAreas, sizeof areas)) { std::printf("00a5c700_TEST FAIL line %d\n", __LINE__); return 1; }
    for (int i = 0; i < 3; ++i) {
        Area& area = sameAreas[order[i]];
        area.NextFree = same.FirstFree; area.Status = 'a'; same.FirstFree = &areas[order[i]];
        FreeArea(&pool, 0, areas[order[i]].Data);
        if (std::memcmp(&pool, &same, sizeof pool) || std::memcmp(areas, sameAreas, sizeof areas)) { std::printf("00a5c700_TEST FAIL line %d\n", __LINE__); return 1; }
    }
    std::printf("00a5c700_TEST PASS\n");
    return 0;
}
