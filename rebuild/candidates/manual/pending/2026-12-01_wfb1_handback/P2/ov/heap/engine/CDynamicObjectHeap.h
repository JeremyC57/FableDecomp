#ifndef FABLE_ENGINE_CDYNAMICOBJECTHEAP_H
#define FABLE_ENGINE_CDYNAMICOBJECTHEAP_H
#include "rebuild_abi.h"
#ifdef FABLE_RETAIL_CDYNAMICOBJECTHEAP_INLINE_CTOR_DTOR
#include "fable_compiler.h"
#endif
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
#ifdef FABLE_RETAIL_CDYNAMICOBJECTHEAP_INLINE_CTOR_DTOR
 // wfb1 opt-in (2026-12-01; rows 0x00B495A0 / 0x00B495F0 ??1, 0x0122AD00 / 0x0122AD20 the atexit destructors of the
 // LOCAL_HEAP_CEngineLightingManager__* statics): FableWin.pdb ??0?$CDynamicObjectHeap@...@@QAE@_N@Z and ??1?$CDynamicObjectHeap@...@@UAE@XZ,
 // both inline in retail. The constructor is the body the landed dynamic initializers 0x012246E0 / 0x01224730 expand (FreeList threaded
 // through StartBlock, last entry first; FABLE_FORCEINLINE as those rows spell it: plain inline is called out of line, 24 v 72 bytes); the destructor is `Release();` (the own vtable store, the direct call of slot 1, then
 // ~CDynamicObjectHeapBase 0x00F36C90: retail 0x00B496B0 / 0x00B495A0 / 0x0122AD00).
 FABLE_FORCEINLINE CDynamicObjectHeap(bool allow_heap_to_grow){
  AllowHeapToGrow=allow_heap_to_grow;FreeList=0;StartBlock.NextEntry=0;
  for(long i=0;i<BlockCount;++i){CObjectEntry* entry=&StartBlock.Blocks[i];entry->NextEntry=FreeList;FreeList=entry;}
 }
 virtual ~CDynamicObjectHeap(){Release();}
#else
 CDynamicObjectHeap(bool);
 virtual ~CDynamicObjectHeap();
#endif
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
#endif
