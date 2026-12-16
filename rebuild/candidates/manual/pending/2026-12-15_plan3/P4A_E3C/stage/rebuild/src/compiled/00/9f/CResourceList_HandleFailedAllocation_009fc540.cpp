// CResourceList::HandleFailedAllocation(unsigned long) -- the failed-allocation hook unloads the least recently used resource: UnloadNextResource(0)
// Leaf: ?HandleFailedAllocation@CResourceList@@UAE_NK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009FC540, 13 bytes: the argument slot is overwritten with 0 and the body tail-jumps to
//   CResourceList::UnloadNextResource 0x009FC170 (`mov dword ptr [esp+4],0; jmp`).
// Identity (P4A_E3C): self ?HandleFailedAllocation@CResourceList@@UAE_NK@Z, the CFailedAllocationHandler slot 1 override in CResourceList's
//   vftable 0x0129C808 (RTTI .?AVCResourceList@@), in the Ego_r.pdb and FableWin.pdb name sets; declared by engine/CResourceList.h
//   (FABLE_RETAIL_CRESOURCELIST). Was the free stand-in _CResourceList_HandleFailedAllocation@4. Callee ?UnloadNextResource@CResourceList@@QAE_NK@Z
//   (the landed row 0x009FC170's leaf; header opt-in FABLE_RETAIL_CRESOURCE_UNLOAD_NEXT_PASS33), was _Helper_9fc540@4.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE_UNLOAD_NEXT_PASS33
#include "engine/CResourceList.h"

bool CResourceList::HandleFailedAllocation(unsigned long)
{
    return UnloadNextResource(0);
}
