// std::vector<CCardPositionsDef>::_M_fill_insert(CCardPositionsDef* pos, unsigned int n, const CCardPositionsDef& x) -- STLport vector insert(pos, n, x) for the 72-byte card position defs: shift the tail in place when capacity allows, else grow through _M_insert_overflow
// Leaf: ?_M_fill_insert@
// Retail: Fable.exe (TLC, VC7.1) @ 0x004F9DF8, 362 bytes, thiscall `ret 0Ch`, ebp frame (the size-optimised /Gr defs TU).
//   Catalog "Vector_Insert_Multiple_Elements" is descriptive: x_copy's vtable 0x012439DC is CCardPositionsDef's.
// Callees: CParentDefClassBase copy constructor @ 0x0046EE98 and operator= @ 0x00431ED0, vector<C2DVector> copy
//   constructor @ 0x004EBE1A and operator= @ 0x0046EABD (the Offset member), _Construct @ 0x004EBDF1 (__fastcall),
//   __copy_backward_ptrs @ 0x004F9F62 (__fastcall, `stosb` tag), uninitialized_fill_n @ 0x004FA087 (tag-less, __fastcall),
//   ~CCardPositionsDef @ 0x004F9CFC (manifest "CTCInventoryItem::OnDie", propagated), _M_insert_overflow @ 0x004F9FA3.
// Layout: CCardPositionsDef (Ego_r.pdb 0x50 with a 16-byte vector; retail 0x48 = `push 48h`): CParentDefClassBase
//   (0x39 bytes, byte-packed: CDefClassBase + InstantiationName + SubDefInfoMap) + vector<C2DVector> Offset +0x3C.
// Shape: the 0x004EDB3E model; x_copy's copy constructor and the fills' operator= are inline memberwise
//   (`__forceinline`), the destructor out of line.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCARDPOSITIONSDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_THEME_FILL_HELPERS_PASS30
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_DECL_ONLY
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_CCARDPOSITIONSDEF_COPY_FORCEINLINE
#define FABLE_RETAIL_CCARDPOSITIONSDEF_ASSIGN_FORCEINLINE
#include "fable_compiler.h"
#include "engine/CSubDefClassBase.h"
#pragma optimize("s", on)
#include "engine/CCardPositionsDef.h"

namespace std {
template <> CCardPositionsDef* FABLE_FASTCALL __copy_backward_ptrs(CCardPositionsDef* first, CCardPositionsDef* last, CCardPositionsDef* result,
                                                                   const __false_type&);                    // 0x004F9F62
// Inline-budget: STLport's body, forced; Fable.exe expands both calls.
template <> FABLE_FORCEINLINE void fill(CCardPositionsDef* first, CCardPositionsDef* last, const CCardPositionsDef& value)
{
    for (; first != last; ++first)
        *first = value;
}
}

template void std::vector<CCardPositionsDef>::_M_fill_insert(CCardPositionsDef*, unsigned int, const CCardPositionsDef&);
