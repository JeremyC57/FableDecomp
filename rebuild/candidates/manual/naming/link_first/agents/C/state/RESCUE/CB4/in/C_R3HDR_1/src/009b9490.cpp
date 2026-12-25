// SGI sort of pair<unsigned long, CDefinitionManager::CDefClassInfo> (24 bytes) -- introsort loop @ 0x009B9320 to depth 2*lg(n), then the final insertion sort @ 0x009B91F0
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009B9490, oracle length 83 bytes.
// Leaf: ??$sort@PAU?$pair@KVCDefClassInfo@CDefinitionManager@@@std@@V?$CKeyPairCompareLess@KVCDefClassInfo@CDefinitionManager@@@@@std@@YIXPAU?$pair@KVCDefClassInfo@CDefinitionManager@@@0@0V?$CKeyPairCompareLess@KVCDefClassInfo@CDefinitionManager@@@@@Z
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push ebx ; push edi ; mov ebx,edx ; mov edi,ecx ; cmp edi,ebx ; je E ; (n = (last - first) / 24) ; xor ecx,ecx ; cmp eax,1 ; je K ; L: sar eax,1 ; inc ecx ; cmp eax,1 ; jne L ; K: push ebp ; mov ebp,[comp] ; push ebp ; lea eax,[ecx+ecx] ; push eax ; push 0 ; mov edx,ebx ; mov ecx,edi ; call __introsort_loop ; push ebx ; mov edx,esi ; mov ecx,edi ; call __final_insertion_sort ; pop ebx ; E: pop edi ; pop esi ; ret 4
// SGI-STL `sort(first, last, comp)`: for a non-empty range run `__introsort_loop(first, last,
// (T*)0, __lg(last - first) * 2, comp)` (`__lg` is the shift-count loop) and then
// `__final_insertion_sort` out of line @ 0x009B91F0.
// The comparator is a 4-byte functor passed by value. /Gr TU (__fastcall: first in ecx, last
// in edx, comp on the stack). Labels (`make_heap`, `HeapSort`, `Introsort_TripletPartition`) are
// propagated; the body is SGI's `sort`. One of 10 bodies of this shape.
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#define FABLE_RETAIL_STLP_SORT_FINAL_INSERTION_OUTOFLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATEDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER_CLASSINFO_PUBLIC
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CDEFPOINTER_POINTER_CTOR_ADOPT
#include <string.h>
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"
typedef CDefinitionManager::CDefClassInfo CDefClassInfo;
#include "engine/CVectorMap.h"
typedef std::pair<unsigned long, CDefClassInfo> CDefClassInfoPair;

template void __fastcall std::sort<CDefClassInfoPair*, CKeyPairCompareLess<unsigned long, CDefClassInfo> >(CDefClassInfoPair*, CDefClassInfoPair*, CKeyPairCompareLess<unsigned long, CDefClassInfo>);
