// std::__uninitialized_copy<CWideString*, CWideString*>(CWideString*, CWideString*, CWideString*, const __false_type&) -- copy-construct [first, last) into raw storage, return the end
// Retail: Fable.exe @ 0x00433D8A, 41 bytes, __fastcall (first in ecx, last in edx, result + the __false_type tag on the
// stack, `ret 8`), returns the end in eax; callers 0x00433DDB and 0x00433F45. Catalog label
// std::_Uninit_copy<CArray<CRandomAppearanceMorph::CBodyPartMesh>*, ...> is wrong: the element is 4 bytes and is built
// by the CWideString copy constructor (0x0099B720, landed as CWideString::CWideString) behind a placement-new null test.
// The /O2 instance of the same template is landed at 0x0040DD60.
// Layout: CWideString is one 4-byte pointer (its copy ctor stores [this] = 0, then shares the source's buffer).
// Opt: size TU (unaligned entry; the loop condition is entered with a `jmp`, no 16-byte loop alignment).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00433d8a (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$__uninitialized_copy@PBVCWideString@@PAV1@@std@@YIPAVCWideString@@PBV1@0PAV1@ABU__false_type@0@@Z
// Flags: /O2 /Oy /W3 /Gr /Os
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#include "fable_string.h"
#include "stlport/fable_containers.h"
template CWideString* std::__uninitialized_copy<const CWideString*, CWideString*>(const CWideString*, const CWideString*, CWideString*, const std::__false_type&);
