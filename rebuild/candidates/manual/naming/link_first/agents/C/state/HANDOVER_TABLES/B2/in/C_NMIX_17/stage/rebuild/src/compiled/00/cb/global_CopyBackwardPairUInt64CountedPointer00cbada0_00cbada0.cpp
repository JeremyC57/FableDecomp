// std::__copy_backward(first, last, result, const random_access_iterator_tag&, int*) over std::pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > -- STLport backward copy, returns the moved-back result
// Leaf: ??$__copy_backward@PAU?$pair@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@@std@@PAU12@H@std@@YIPAU?$pair@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CBADA0, length 139 bytes, __fastcall (first ecx, last edx; result, the tag reference and the distance pointer on the
//   stack), `ret 0Ch`.
// Identity: the element of CScriptBase::EntityScripts, sorted by __introsort_loop 0x00CBD700 and __insertion_sort 0x00CBCF20 under this spelling.
// Callee: operator delete 0x00BFE9BC (the count block; its destroy function goes through slot +4).
// Shape: the loop of the landed row 0x00CD2C7C; the implicit pair assignment copies the key and expands CCountedPointer::operator= (engine/CCountedPointer.h). The count
//   runs down in the dead `result` argument slot. Backward twin of 0x00CBB120.
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_PASS22_COPY_BACKWARD_FASTCALL
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
class CActiveEntityScriptBase;

typedef std::pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > TEntry;
template TEntry* FABLE_FASTCALL std::__copy_backward<TEntry*, TEntry*, int>(TEntry*, TEntry*, TEntry*, const std::random_access_iterator_tag&, int*);
