// std::__copy_ptrs(const T* first, const T* last, T* result, const __false_type&) for pair<EBodyLocation, CWoundMorphs::CEntry> -- STLport 4.6 assignment copy of a range of 44-byte records
// Leaf: ??$__copy_ptrs@PBU?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@std@@PAU12@@std@@YIPAU?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@0@PBU10@0PAU10@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00673760, `ret 8`: first in ecx, last in edx, result and the tag reference on the stack.
// Callers: the vector's operator= 0x00674520, which already binds this spelling.
// B_SH_VECOVF_POD (2026-12-22): the body is the shared stlport/fable_containers.h one, instantiated on the real element type; the row-local model is gone. Bytes unchanged.
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/CWoundMorphs.h"
template std::pair<EBodyLocation, CWoundMorphs::CEntry>* __fastcall std::__copy_ptrs(const std::pair<EBodyLocation, CWoundMorphs::CEntry>*, const std::pair<EBodyLocation, CWoundMorphs::CEntry>*, std::pair<EBodyLocation, CWoundMorphs::CEntry>*, const std::__false_type&);
