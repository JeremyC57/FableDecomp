// std::vector<CEnvironmentThemeDef>::operator=(const vector& __x) -- STLport assignment: reallocate past the capacity, else assign over the live elements (destroying the surplus) or assign and copy-construct the tail; returns *this
// Leaf: ??4?$vector@VCEnvironmentThemeDef@@V?$allocator@VCEnvironmentThemeDef@@@std@@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00472EDA, length 327 bytes (`ret 4`); size-optimised def TU (same TU as the landed
//          COpinionDeedReactionDefVector::operator= @ 0x00471CC5, whose model this is).
// Pragma: #pragma optimize("s", on) -- ebp frame, `mov esi,0C4h` element size kept in esi, `imul 0C4h` scaling.
// Callees: _M_allocate_and_copy @ 0x004734B7 (manifest "EnvironmentTheme_AllocCopy"), _M_clear @ 0x00473023 (manifest
//          "CActiveFile::OnReadFinished" is propagated), CEnvironmentThemeDef::operator= @ 0x00473046, the CEnvironmentThemeDef
//          copy ctor @ 0x0047318D, __destroy_aux @ 0x00450B1B (__fastcall first/last in ecx/edx + the __false_type tag by
//          reference; manifest "vector<CIntelligentPointer<CThing const>>::_Destroy" is a byte twin).
// Identity: the manifest label "CActiveFile::AssignEnvironmentThemes" is propagated; the element size 0xc4 and the callees
//          name CEnvironmentThemeDef (its copy ctor is landed as 0x0047318D).
// Shape: STLport 4.x `vector::operator=` with a non-trivial element: the copy loops call the element operator=, the surplus
//          goes through `_Destroy(__i, _M_finish)` -> `__destroy_aux(..., __false_type)` with a NAMED tag local (homed in the
//          dead `__x` slot), the tail through placement-new copy construction (null test); the helpers are __forceinline.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENVIRONMENTTHEMEDEF_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_COPY_SIZE_FORCEINLINE
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CEnvironmentThemeDef.h"
#pragma optimize("s", on)
template std::vector<CEnvironmentThemeDef>& std::vector<CEnvironmentThemeDef>::operator=(const std::vector<CEnvironmentThemeDef>&);
#pragma optimize("y", on)   // the state at the end of the unit is the one VC7.1 compiles the template instances with
