// CHandleBasedMemoryPool::InternalSetResource(long handle, void* resource) -- point the handle's area at another resource
// Leaf: ?InternalSetResource@CHandleBasedMemoryPool@@IAEXJPAX@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A028B0, length 22 bytes. Protected in Ego_r.pdb and FableWin.pdb. Called by CMovableResourceMemoryPool::AllocateResource 0x00A62E40.
// Model: the shared engine/CHandleBasedMemoryPool.h; Handles (+0x438) holds one CHandleInfo for each handle, whose Header starts with the resource.
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_DEFRAG
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_FREELISTS
#include "engine/CHandleBasedMemoryPool.h"

void CHandleBasedMemoryPool::InternalSetResource(long handle, void* resource)
{
    Handles[handle].Header->Resource = resource;
}
