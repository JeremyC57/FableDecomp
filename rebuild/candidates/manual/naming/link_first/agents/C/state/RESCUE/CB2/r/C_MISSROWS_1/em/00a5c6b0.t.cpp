// Behaviour test for 0x00A5C6B0, CSimpleMemoryPool::CMemoryBlock::CMemoryBlock(data, size). It links the row's object.
// A block over memory of somebody else: class table, the data and its size, one reference, not the owner, no next block.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Construct@16=??0CMemoryBlock@CSimpleMemoryPool@@QAE@PAEK@Z")
#pragma comment(linker, "/alternatename:_BlockTable=??_7CMemoryBlock@CSimpleMemoryPool@@6B@")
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
struct Block { const void* Table; long References; unsigned char* Data; bool OwnsData; unsigned long Size; Block* Next; unsigned long Behind; };
extern "C" Block* __fastcall Construct(Block* block, int, unsigned char* data, unsigned long size);
extern "C" const void* const BlockTable[];

int main()
{
    unsigned char memory[64];
    std::memset(memory, 0x5A, sizeof memory);
    for (int i = 0; i < 3; ++i) {
        Block block, want;
        std::memset(&block, 0xCD, sizeof block); want = block;
        unsigned char* data = i == 2 ? 0 : memory + i; unsigned long size = i * 32;
        want.Table = BlockTable; want.References = 1; want.Data = data; want.OwnsData = false; want.Size = size; want.Next = 0;
        if (Construct(&block, 0, data, size) != &block || std::memcmp(&block, &want, sizeof block)) { std::printf("00a5c6b0_TEST FAIL line %d\n", __LINE__); return 1; }
    }
    for (int k = 0; k < 64; ++k) if (memory[k] != 0x5A) { std::printf("00a5c6b0_TEST FAIL line %d\n", __LINE__); return 1; }
    std::printf("00a5c6b0_TEST PASS\n");
    return 0;
}
