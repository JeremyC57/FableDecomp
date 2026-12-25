// 0045cc79 Vector<Record24_0045cc79>::Assign
// Flags: /O1 /Oy-
// Leaf: Assign
// Layout: retail 0045cc79 reads vector pointers at +0,+4,+8; signed pointer differences divide by 24. Element identity remains uncertain.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_COPY_SIZE_FORCEINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CAppearanceModifierGraphics.h"
template std::vector<CAppearanceModifierGraphics::CEntry >& std::vector<CAppearanceModifierGraphics::CEntry >::operator=(const std::vector<CAppearanceModifierGraphics::CEntry >&);
