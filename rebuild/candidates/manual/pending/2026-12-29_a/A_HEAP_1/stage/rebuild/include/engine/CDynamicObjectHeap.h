#ifndef FABLE_ENGINE_CDYNAMICOBJECTHEAP_H
#define FABLE_ENGINE_CDYNAMICOBJECTHEAP_H
#include "rebuild_abi.h"
#ifdef FABLE_RETAIL_CDYNAMICOBJECTHEAP_CTOR_INLINE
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
#ifdef FABLE_RETAIL_CDYNAMICOBJECTHEAP_CTOR_INLINE
 // wfh4 F-WB1-HEAP opt-in (2026-12-01; the wfb1 P2 overlay): FableWin.pdb ??0?$CDynamicObjectHeap@...@@QAE@_N@Z, inline in retail.
 // The body the landed dynamic initializers 0x012246E0 / 0x01224730 expand (FreeList threaded through StartBlock, last entry
 // first). FABLE_FORCEINLINE as those rows spell it: plain inline is called out of line there (24 v 72 bytes).
 FABLE_FORCEINLINE CDynamicObjectHeap(bool allow_heap_to_grow){
  AllowHeapToGrow=allow_heap_to_grow;FreeList=0;StartBlock.NextEntry=0;
  for(long i=0;i<BlockCount;++i){CObjectEntry* entry=&StartBlock.Blocks[i];entry->NextEntry=FreeList;FreeList=entry;}
 }
#else
 CDynamicObjectHeap(bool);
#endif
#ifdef FABLE_RETAIL_CDYNAMICOBJECTHEAP_DTOR_INLINE
 // wfh4 F-WB1-HEAP opt-in (2026-12-01; the wfb1 P2 / P3 / P4 overlays merged): FableWin.pdb ??1?$CDynamicObjectHeap@...@@UAE@XZ,
 // header-inline in retail: `Release();` (own vftable store, the direct call of slot 1, then ~CDynamicObjectHeapBase 0x00F36C90).
 // The static heaps' atexit destructors (0x0122AC70 / AC90 / ACB0 / AD00 / AD20 / AD40) and the scalar deleting destructors
 // expand it; 0x00AF89A0 / 0x00AF89F0 / 0x00B495A0 / 0x00B49640 are its out-of-line copies.
 virtual ~CDynamicObjectHeap(){Release();}
#else
 virtual ~CDynamicObjectHeap();
#endif
#ifdef FABLE_RETAIL_CDYNAMICOBJECTHEAP_BODIES
 void* Alloc(long debug_check_size);
#else
 void* Alloc(long debug_check_size){
  CObjectEntry* entry=FreeList;
  if(!entry){if(AllowHeapToGrow){CreateMoreBlocks();entry=FreeList;}else return 0;}
  ++AllocCount;FreeList=entry->NextEntry;return entry;
 }
#endif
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
#ifdef FABLE_RETAIL_CDYNAMICOBJECTHEAP_BODIES
// Opt-in (A_HEAP_1): the member bodies behind the out-of-line copies of <12,16>, <72,16> and <56,16> (0x00B48BE0..0x00B49710). FreeList is
// read again at every store. CreateMoreBlocks writes each link twice, as Fable.exe does (0x00B48F55 and 0x00B48F5E).
template<long ObjectSize,long BlockCount> CDynamicObjectHeap<ObjectSize,BlockCount>::CDynamicObjectHeap(bool allow_heap_to_grow){
 AllowHeapToGrow=allow_heap_to_grow;FreeList=0;StartBlock.NextEntry=0;
 for(long i=0;i<BlockCount;++i){StartBlock.Blocks[i].NextEntry=FreeList;FreeList=&StartBlock.Blocks[i];}
}
template<long ObjectSize,long BlockCount> void* CDynamicObjectHeap<ObjectSize,BlockCount>::Alloc(long debug_check_size){
 if(FreeList==0){if(AllowHeapToGrow)CreateMoreBlocks();else return 0;}
 ++AllocCount;
 CObjectEntry* entry=FreeList;FreeList=entry->NextEntry;return entry;
}
template<long ObjectSize,long BlockCount> void CDynamicObjectHeap<ObjectSize,BlockCount>::Release(){
 while(StartBlock.NextEntry){
  CObjectAllocatorBlockEntry* next=StartBlock.NextEntry->NextEntry;
  delete StartBlock.NextEntry;StartBlock.NextEntry=next;
 }
 FreeList=0;
}
template<long ObjectSize,long BlockCount> void CDynamicObjectHeap<ObjectSize,BlockCount>::CreateMoreBlocks(){
 ++TotalAllocatorBlocks;
 CObjectAllocatorBlockEntry* block=new CObjectAllocatorBlockEntry;
 block->NextEntry=StartBlock.NextEntry;StartBlock.NextEntry=block;
 for(long i=0;i<BlockCount;++i){block->Blocks[i].NextEntry=FreeList;block->Blocks[i].NextEntry=FreeList;FreeList=&block->Blocks[i];}
}
#endif
#endif
