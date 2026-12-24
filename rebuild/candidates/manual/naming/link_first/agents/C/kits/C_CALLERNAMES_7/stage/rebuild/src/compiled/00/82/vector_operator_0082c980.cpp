// vector::operator=(const vector& x) -- STLport vector<CMinimapData::MinimapTheme> copy assignment: reallocate and copy when x outgrows the capacity, else assign over the live elements and copy-construct the tail
// Leaf: ??4?$vector@W4MinimapTheme@CMinimapData@@V?$allocator@W4MinimapTheme@CMinimapData@@@std@@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0082C980, 222 bytes (+2 int3), thiscall `ret 4`.
// Identity: the 4-byte element sits at +8 of CMinimapData (Ego_r.pdb MinimapThemeList, vector<CMinimapData::MinimapTheme>,
//   the record 0x0082CB70 copies); the callers 0x0082CB29 / 0x0082CD37 are the CMinimapData assignment loops. The catalog
//   label "std_Move_UintVector" is descriptive. An enum element has no STLport __type_traits specialisation, so every
//   path takes the __false_type form: the element-wise __copy loop (no memmove) and the out-of-line
//   __uninitialized_copy.
// Callees: vector::_M_allocate_and_copy(n, first, last) @ 0x0082C450 (thiscall), __uninitialized_copy(first, last,
//   result, const __false_type&) @ 0x0082C420 (__fastcall, landed), free @ 0x00BFEA14 (the inline _M_clear).
// Shape: STLport 4.x `vector::operator=` verbatim, the `_M_finish = _M_start + xlen` tail duplicated into each branch;
//   the tag of the uninitialized copy is homed on the dead `x` argument slot. Same-TU noinline stand-ins for the two
//   callees (only operator= is graded); explicit instantiation of operator=. Lever: `__copy` / `__copy_ptrs` are
//   `__forceinline` -- plain `inline` leaves the __false_type copy as a cdecl call (206v222).
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_COPY_SIZE_FORCEINLINE
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_MINIMAP_THEME_GRID_PASS31
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_TEXTUREMIPMAP
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CTexture.h"
#include "engine/CSurface.h"
#include "engine/CMinimapData.h"
template std::vector<CMinimapData::MinimapTheme>& std::vector<CMinimapData::MinimapTheme>::operator=(const std::vector<CMinimapData::MinimapTheme>&);
