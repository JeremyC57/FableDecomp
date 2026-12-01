#ifndef FABLE_ENGINE_CDYNAMICOBJECTHEAP_H
#define FABLE_ENGINE_CDYNAMICOBJECTHEAP_H
#include "rebuild_abi.h"
// Both original PDB complete retail records. Debug adds heap-only guard bytes to entries.
class CDynamicObjectHeapBase {
public:
 CDynamicObjectHeapBase();
 virtual ~CDynamicObjectHeapBase();
 static void FABLE_FASTCALL RefCountedReleaseAllHeaps();
 void RefCountedRelease();
 virtual void Release()=0;
protected:
 long AllocCount,TotalAllocatorBlocks;
 bool RefCountReleaseEnabled;
 static CDynamicObjectHeapBase* HeapList;
 CDynamicObjectHeapBase* HeapNext;
};
template<long ObjectSize,long BlockCount> class CDynamicObjectHeap:public CDynamicObjectHeapBase {
public:
 CDynamicObjectHeap(bool);
 virtual ~CDynamicObjectHeap();
 void* Alloc(long debug_check_size){
  CObjectEntry* entry=FreeList;
  if(!entry){if(AllowHeapToGrow){CreateMoreBlocks();entry=FreeList;}else return 0;}
  ++AllocCount;FreeList=entry->NextEntry;return entry;
 }
#ifdef FABLE_RETAIL_CDYNAMICOBJECTHEAP_FREE_INLINE
 // NF183 opt-in (2026-11-20, q4502 / q4505; rows 0x00B49AA0 / 0x00B49A40 / 0x00B49FE0 / 0x00B47980): FableWin.pdb
 // ?Free@?$CDynamicObjectHeap@...@@QAEXPAX@Z, inline in retail: AllocCount decremented, the entry pushed on FreeList, and
 // RefCountedRelease (0x00F36CA0) when the count reaches 0 with release enabled (the landed rows' local models had this body).
 void Free(void* object){
  --AllocCount;((CObjectEntry*)object)->NextEntry=FreeList;FreeList=(CObjectEntry*)object;
  if(AllocCount==0&&RefCountReleaseEnabled)RefCountedRelease();
 }
#else
 void Free(void*);
#endif
private:
 virtual void Release();
 long GetTotalBytesAllocated()const;
 long GetTotalBytesFree()const;
 void CreateMoreBlocks();
 struct CObjectEntry {CObjectEntry* NextEntry;unsigned char Pad[ObjectSize-4];};
 struct CObjectAllocatorBlockEntry {CObjectEntry Blocks[BlockCount];CObjectAllocatorBlockEntry* NextEntry;};
 CObjectEntry* FreeList;
 CObjectAllocatorBlockEntry StartBlock;
 bool AllowHeapToGrow;
};
#ifdef FABLE_RETAIL_CDYNAMICOBJECTHEAP_DTOR_INLINE
// wfb1 opt-in (WFB1P3, 2026-12-01; rows 0x0122AC70 / 0x0122AD40, the atexit destructors of the static heaps 0x013D2E38 / 0x01437450):
// FableWin.pdb ??1?$CDynamicObjectHeap@...@@UAE@XZ, header-inline in retail: the atexit destructors and the scalar deleting destructors
// (0x00AF8A40, 0x00B49710) expand it (own vftable store, Release() called directly, then the out-of-line ~CDynamicObjectHeapBase
// 0x00F36C90); the out-of-line copies are 0x00AF89A0 / 0x00B49640. Add-only: without the macro the declaration above is unchanged.
template<long ObjectSize,long BlockCount> inline CDynamicObjectHeap<ObjectSize,BlockCount>::~CDynamicObjectHeap(){Release();}
#endif
#endif
