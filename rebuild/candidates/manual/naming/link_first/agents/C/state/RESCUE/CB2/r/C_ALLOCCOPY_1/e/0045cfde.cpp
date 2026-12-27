// 0045cfde Vector<Record12_0045cfde>::Assign
// Flags: /O1 /Oy-
// Leaf: Assign
// Layout: retail 0045cfde reads vector pointers at +0,+4,+8; signed pointer differences divide by 12. Element identity remains uncertain.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_COPY_SIZE_FORCEINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "rebuild_abi.h"
#include "engine/CSoundPair.h"
template std::vector<std::pair<unsigned long, CSoundPair> >& std::vector<std::pair<unsigned long, CSoundPair> >::operator=(const std::vector<std::pair<unsigned long, CSoundPair> >&);
