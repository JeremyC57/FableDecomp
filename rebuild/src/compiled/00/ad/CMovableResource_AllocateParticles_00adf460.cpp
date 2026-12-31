// Leaf: ?AllocateArrays@CParticleProgram@@AAE_NKAAVCMovableResourceMemoryPool@@@Z
// CMovableResource::AllocateParticles(unsigned long, CMovableResourceMemoryPool*) -- allocate a movable block of count 16-byte particles from the pool and cache its pointer
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ADF460, 101 bytes (`ret 8`).
// Callees: CMovableResourceMemoryPool::AllocateResource(long*, CMovableResource*, ulong, ulong) @ 0x00A62E40,
//   CHandleBasedMemoryPool::GetPointerFromHandle(long) @ 0x00A026B0.
// Layout (retail): memory handle +0x138, pool +0x13c, particle array +0xc0 (the owning particle class derives from
//   CMovableResource; its own header is not generated, so a local descriptive model is used).
// Shape: the 64-bit size guard `mul edx ; test edx,edx ; ja ; cmp eax,-1 ; jbe` is an `unsigned __int64` product
//   compared against 0xFFFFFFFF; the pool argument stays in ecx for the allocate call (its store sinks above);
//   the handle member is read inline as the argument (a named local moves it into ebx).
#define FABLE_RETAIL_CPARTICLEPROGRAM
#define FABLE_RETAIL_CPARTICLEPROGRAM_READ_PASS24
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL
#define FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL
#include "engine/CDataInputStream.h"
#include "engine/CParticleProgram.h"
#include "engine/CMovableResourceMemoryPool.h"
#include "engine/C4DVector.h"

bool CParticleProgram::AllocateArrays(unsigned long count, CMovableResourceMemoryPool& pool)
{
    MemoryPool = &pool;
    if ((unsigned __int64)count * sizeof(C4DVector) > 0xFFFFFFFF)
        return false;
    if (!pool.AllocateResource(&MemoryHandle, this, count * sizeof(C4DVector), 0))
        return false;
    NonSimPositions = (C4DVector*)MemoryPool->GetPointerFromHandle(MemoryHandle);
    return true;
}
