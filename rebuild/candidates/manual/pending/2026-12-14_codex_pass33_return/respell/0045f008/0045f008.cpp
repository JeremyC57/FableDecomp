// Leaf: ??$_M_allocate_and_copy@PBM@?$vector@MV?$allocator@M@std@@@std@@IAEPAMIPBM0@Z
// Flags: /Gr
// Inline-budget: size-built vector assignment calls this protected member template.
// The implementation is shared with the two camera solver instantiations.
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_ORIGINAL_TRUE_UNINIT_COPY_PASS22
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_VECTOR_ULONG_ERASE_COPY_PASS27
#define FABLE_RETAIL_CAMERA_ROOT_ASSIGN_PASS33
#define FABLE_RETAIL_PALETTE_VECTOR_BASE_SIZE_PASS30
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_VECTOR_C
#include "stlport/fable_containers.h"
namespace {
// Fidelity: scaffolding, not retail. Only takes the address of the shared
// protected member so the compiler emits its standalone COMDAT.
struct Owner : std::vector<float> {
    typedef float* (std::vector<float>::*Grow)(unsigned,const float*,const float*);
    static Grow Reference();
};
Owner::Grow Owner::Reference()
{
    return &Owner::_M_allocate_and_copy<const float*>;
}
}
