// __copy_ptrs(const CFireHeartPatternDef* first, const CFireHeartPatternDef* last, CFireHeartPatternDef* result, const __false_type&) -- STLport assignment copy of a CFireHeartPatternDef range: n = last - first element assignments, returns the end of the destination
// Leaf: ??$__copy_ptrs@PBVCFireHeartPatternDef@@PAV1@@std@@YIPAVCFireHeartPatternDef@@PBV1@0PAV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D34FD0, 74 bytes, `__fastcall` (first in ecx, last in edx, result and the
//   tag on the stack: `ret 8`). Callers: vector<CFireHeartPatternDef>::operator= @ 0x00D34DEC / 0x00D34E14.
// Label correction: the catalog "std_vector_CConversation_CopyElements" names the wrong element: the 0x34-byte element is
//   CFireHeartPatternDef (CDefClassBase 0x25 packed bytes + vector<bool> PadActive +0x28; its construct @ 0x00D34EC0 stores
//   vtable 0x012CCC50), not CConversation (Ego_r.pdb 108 bytes, four vectors). 0x00431F10 (manifest
//   "CThingBuildingDef::operator=") is the shared CDefClassBase::operator=, 0x00462E78 ("CSimpleMemoryPool_AssignFrom")
//   is vector<bool>::operator=.
// Callees: CDefClassBase::operator=(const CDefClassBase&) @ 0x00431F10, vector<bool>::operator=(const vector<bool>&) @
//   0x00462E78.
// Shape: speed TU (no pragma). STLport 4.6 `__copy_ptrs(..., __false_type)` with the random-access `__copy` inline:
//   `for (ptrdiff_t n = last - first; n > 0; --n) { *result = *first; ++first; ++result; }`; the element's implicit
//   operator= (base part, then PadActive) is inlined; first is kept as result + (first - result) in edi, n in ebx,
//   the divide by 0x34 is the 0x4EC4EC4F multiply. With plain `inline` VC7.1 keeps __copy out of line (the inlined
//   element operator= makes it too big: `push 0 ; lea eax,[esp+8] ; call`, 25 v 74); `__forceinline` on __copy
//   reproduces retail's single body.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#define FABLE_RETAIL_CFIREHEARTPATTERNDEF_IMPLICIT_ASSIGN
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CFireHeartPatternDef.h"
template CFireHeartPatternDef* FABLE_FASTCALL std::__copy_ptrs<const CFireHeartPatternDef*, CFireHeartPatternDef*>(const CFireHeartPatternDef*, const CFireHeartPatternDef*, CFireHeartPatternDef*, const std::__false_type&);
