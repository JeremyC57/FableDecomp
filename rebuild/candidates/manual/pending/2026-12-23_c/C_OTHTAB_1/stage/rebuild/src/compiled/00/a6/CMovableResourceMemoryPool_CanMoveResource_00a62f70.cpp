// CMovableResourceMemoryPool::CanMoveResource(void* resource, long handle) -- ask the resource; no resource, no move
// Leaf: ?CanMoveResource@CMovableResourceMemoryPool@@MAE_NPAXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A62F70, slot 2 of the class table 0x0129D6A0. Name: Ego_r.pdb and FableWin.pdb.
// Callee: CMovableResource::CanRelocateData(long) const, slot 2 of the resource's own class table.
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL
#define FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL
#define FABLE_RETAIL_CMOVABLERESOURCE
#include "engine/CMovableResourceMemoryPool.h"
#include "engine/CMovableResource.h"

bool CMovableResourceMemoryPool::CanMoveResource(void* resource, long handle)
{
    if (resource)
        return static_cast<const CMovableResource*>(resource)->CanRelocateData(handle);
    return false;
}
