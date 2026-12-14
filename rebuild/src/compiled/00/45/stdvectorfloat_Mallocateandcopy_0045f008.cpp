// std::vector<float>::_M_allocate_and_copy(unsigned int n, const T* first, const T* last) -- STLport growth helper: allocate n elements and copy-construct [first, last) into the block, return it
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045F008, 50 bytes, thiscall `ret 0Ch` (`this` unused: the allocator is empty), frame pointer.
// Identity (proven): its callee is the landed __uninitialized_copy<const float*, float*> 0x0045EFE5 (which names this caller); called from vector<float>::operator= 0x0045EF2D.
// Callees: malloc 0x00BFEA0E (allocator::allocate), __uninitialized_copy(first, last, result, const __true_type&) 0x0045EFE5
//   (__fastcall; the empty tag temporary homed in the dead n slot, `lea eax,[ebp+0Bh]`).
// Shape (family K095, representative 0x0045F008): the landed STLport `_M_allocate_and_copy` (0x00AD04E0) in a frame/size TU
//   (`optimize("y", off)` + `("s", on)`) with the copy out of line.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0045f008 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
