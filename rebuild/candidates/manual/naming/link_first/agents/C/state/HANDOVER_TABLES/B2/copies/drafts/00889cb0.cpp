// std::vector::reserve(unsigned int n) -- grow a vector<CBlendedEnvironmentTheme> to capacity n: allocate, copy-construct, destroy and free the old block
// Leaf: ?reserve@?$vector@VCBlendedEnvironmentTheme@NEnvironmentInternal@@V?$allocator@VCBlendedEnvironmentTheme@NEnvironmentInternal@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00889CB0, length 240 bytes (+ int3 padding), `ret 4`.
// Identity: callers 0x00888562, 0x008887C2 and 0x00888846 in the CEnvironmentThemeSetDay code of the environment TU
//   reserve local vectors of 0x1F4-byte NEnvironmentInternal::CBlendedEnvironmentTheme (the element of the landed
//   __destroy_aux 0x006B67A0 and of the uninitialized copy 0x00889700). The catalog label "Vector_Reserve" is
//   descriptive.
// Callees: malloc @ 0x00BFEA0E / free @ 0x00BFEA14 (the STLport malloc allocator), the out-of-line
//   __uninitialized_copy @ 0x00889700 and __destroy_aux @ 0x006B67A0 (both /Gr `__fastcall`, the empty tag by reference).
// Shape: STLport 4.x `vector::reserve`: capacity() and size() as signed pointer differences divided by 500 (`imul
//   0x10624dd3 ; sar 5`), _M_allocate_and_copy + _M_clear inlined when a block exists (the new block parked in the
//   `push ecx` frame word across the copy, the empty tags placed on n's argument slot so n is re-read afterwards),
//   a bare allocate otherwise, then _M_set.
// Model: the shared engine headers with their opt-ins.
#define FABLE_RETAIL_STLP_VECTOR_BASE_FLOAT_SIZE_BODY
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_PALETTE_BUILD_PASS30
#define FABLE_RETAIL_PALETTE_DAY_ASSIGNMENT
#define FABLE_RETAIL_PALETTE_MUTABLE_VECTOR_COPY_PASS30
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_PALETTE_THEME_DTOR_IMPLICIT_PASS30
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_NOINSTANTIATED
#define FABLE_RETAIL_CDEFINITIONMANAGER_PASS22_GETDEF_INDEX_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CENVIRONMENTTHEMEDAYSETDEF
#define FABLE_RETAIL_CBLENDEDENVIRONMENTTHEME_ASSIGN
#define FABLE_RETAIL_CBLENDEDENVIRONMENTTHEME_COPY_CTOR_DECL   // 0x008894A0 is called, its body stays in its own row
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/CEnvironmentThemeDaySetDef.h"
#include "engine/CEnvironmentThemeResourcePallette.h"
#include "engine/CGameDefinitionManager.h"
template void std::vector<NEnvironmentInternal::CBlendedEnvironmentTheme>::reserve(unsigned int);
