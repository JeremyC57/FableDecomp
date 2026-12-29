// std::__copy_backward(first, last, result, const random_access_iterator_tag&, int*) over std::pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> -- STLport backward copy, returns the moved-back result
// Leaf: ??$__copy_backward@PAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@std@@PAU12@H@std@@YIPAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB94D0, length 94 bytes, __fastcall (first ecx, last edx; result, the tag reference and the distance pointer on the
//   stack), `ret 0Ch`.
// Identity: the element of the sort 0x00CBD370 and of __linear_insert 0x00CBB920, which calls it under this name.
// Callee: CCharString::operator= 0x0099EFB0, from the implicit assignment of the 24-byte pair (four key / UID dwords, then PersistScript +0x10; the tail padding stays).
// Shape: the loop of the landed row 0x00CD2C7C; the signed count is computed once and held in ebx. Backward twin of 0x00CB9C80.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_PASS22_COPY_BACKWARD_FASTCALL
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CRuntimeScriptedEntityPersist.h"

typedef std::pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> TEntry;
template TEntry* FABLE_FASTCALL std::__copy_backward<TEntry*, TEntry*, int>(TEntry*, TEntry*, TEntry*, const std::random_access_iterator_tag&, int*);
