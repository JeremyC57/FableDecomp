// Leaf: ??0CInputEventPackage@@QAE@ABV0@@Z
#define FABLE_RETAIL_CINPUTEVENT_COPY
#define FABLE_RETAIL_CINPUTEVENTPACKAGE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "engine/CInputEventPackage.h"
#include "stlport/fable_containers.h"
namespace {
// Fidelity: scaffolding, not retail: the smallest out-of-line use of the implicit copy constructor, so this object emits it.
void EmitInputEventPackageCopy(const CInputEventPackage* p)
{
    CInputEventPackage copy(*p);
}
}
