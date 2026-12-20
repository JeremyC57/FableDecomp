// std::__find(CAsyncLoadingProcessCallback** first, last, CAsyncLoadingProcessCallback* const& val, const random_access_iterator_tag&) -- STLport four-way unrolled pointer search with the remainder switch, returns the first match or last
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A14AC0, oracle length 112 bytes.
// Leaf: ??$__find@PAPAVCAsyncLoadingProcessCallback@@PAV1@@std@@YIPAPAVCAsyncLoadingProcessCallback@@PAPAV1@0ABQAV1@ABUrandom_access_iterator_tag@0@@Z
// Identity: STLport 4.6 _algo.c random-access __find, __fastcall (first in ecx, last in edx). Its caller 0x00A14930 binds this spelling
//   and emits the same pick-any COMDAT.
// Port (B_STDHELP_1): the row-local Find_00a14ac0 stand-in (long* model) is gone; stlport/fable_containers.h + fable_algorithm.h with the
//   existing FABLE_RETAIL_STLP_FIND_NOINLINE_BODY / _FIND_RANDOM_DISPATCH opt-ins (precedent B_STDFIND_1), one explicit instantiation
//   (pick-any; comdat_cmp IDENTICAL to 0x00A14930's copy).
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
class CAsyncLoadingProcessCallback;

template CAsyncLoadingProcessCallback** FABLE_FASTCALL std::__find<CAsyncLoadingProcessCallback**, CAsyncLoadingProcessCallback*>(
    CAsyncLoadingProcessCallback**, CAsyncLoadingProcessCallback**, CAsyncLoadingProcessCallback* const&, const std::random_access_iterator_tag&);
