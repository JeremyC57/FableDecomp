// Leaf: ?InitBuffers@CFileInstaller@@IAEXKK@Z
// CFileInstaller::InitBuffers(unsigned long chunkSize, unsigned long chunkCount) -- record the chunk size/count (+0x64/+0x68), free the old buffers, size the BufferChunks array, allocate every chunk's memory from the global allocator, mark them all available, and GlobalAlloc the read and write buffers
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009C5310, length 139 bytes (+ int3 padding).
// Callees: CFileInstaller::FreeBuffers @ 0x009C5110 (landed; catalog label "~CPatchTesselationEdgeStrip" is propagated),
// CArray<CBufferChunk>::Resize(unsigned long) @ 0x009C7850 (label "vector<CIntelligentPointer<CParticleEmitter>>::resize" propagated),
// the inlined CMemoryAllocator::Allocate: CMemoryAllocator::Create @ 0x009F2870 (PMemoryAllocator 0x013CAA90 null),
// CMemoryAllocator::EnterSynchronisation @ 0x009F2000, CMemoryAllocator::InternalAllocate(long, unsigned long, bool) @ 0x009F2A40, CMemoryAllocator::LeaveSynchronisation @ 0x009F2010;
// KERNEL32 GlobalAlloc (IAT 0x0143FDD4, loaded once into esi).
// Called by the landed CFileInstaller::SetBuffers 0x009C5650 (both arguments forwarded under the lock).
// Layout: Ego_r.pdb CFileInstaller with the retail 12-byte CArray (every member after BufferChunks sits 4 bytes low, and 0x20 low
// past the three 8-byte retail lists): BufferChunks +0x1c, PReadBuffer +0x28, PWriteBuffer +0x2c, AvailableBuffers +0x30,
// BufferChunkSize +0x64, NoBufferChunks +0x68. CBufferChunk = {Mem, Used, IsInput} (8 bytes).
// Shape: the allocation as in the landed AllocVirtual 0x00BD9AF0 (inlined): the block is homed in the dead chunkSize argument slot
// across the unlock, the element store re-reads BufferChunks' first pointer; the unsigned count loop (`jbe`/`jb`).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOMPRESSORZLIB
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "fable_compiler.h"
#include "engine/CMemoryAllocator.h"
#include "engine/CFileInstaller.h"
extern "C" __declspec(dllimport) void* __stdcall GlobalAlloc(unsigned int flags, unsigned long bytes);   // IAT 0x0143FDD4

void CFileInstaller::InitBuffers(unsigned long chunkSize, unsigned long chunkCount)
{
    BufferChunkSize = chunkSize;
    NoBufferChunks = chunkCount;
    ClearBuffers();
    BufferChunks.resize(chunkCount);
    for (unsigned long i = 0; i < chunkCount; ++i)
        BufferChunks.begin()[i].Mem = (unsigned char*)CMemoryAllocator::Allocate(chunkSize, 0);
    AvailableBuffers = chunkCount;
    PReadBuffer = (unsigned char*)GlobalAlloc(0, chunkSize);
    PWriteBuffer = (unsigned char*)GlobalAlloc(0, chunkSize);
}
