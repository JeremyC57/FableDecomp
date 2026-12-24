// CMemoryAllocatorBase::operator delete(void*) -- release the pages of an allocator object.
// Leaf: ??3CMemoryAllocatorBase@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A66750, 15 bytes. Name: Ego_r.pdb 0x00C085C0 and FableWin.pdb 0x033BECC0, both right behind
// CMemoryAllocatorBase::operator new, as here (0x00A66730).
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE
#define FABLE_RETAIL_CMEMORYALLOCATORBASE_OPERATOR_DELETE
#include "engine/CMemoryAllocatorBase.h"
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void*, unsigned long, unsigned long);   // IAT 0x0143FD40 = KERNEL32.dll!VirtualFree

void FABLE_FASTCALL CMemoryAllocatorBase::operator delete(void* p) { VirtualFree(p, 0, 0x8000 /* MEM_RELEASE */); }
