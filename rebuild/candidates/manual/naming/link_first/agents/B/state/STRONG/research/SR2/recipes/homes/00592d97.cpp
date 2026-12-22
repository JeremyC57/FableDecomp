// Leaf: ??0CFadeInFadeOutBase@@QAE@ABV0@@Z
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COPY_FORCEINLINE_PASS26
#define FABLE_RETAIL_CFADEINFADEOUTBASE_OPEN
#define FABLE_RETAIL_CFADEINFADEOUTBASE_NATURAL_PADDING
#pragma optimize("s", on)
#include "engine/CFadeInFadeOutBase.h"
#include "stlport/fable_containers.h"
namespace {
// Fidelity: scaffolding, not retail: the smallest use of the implicit copy constructor (a size TU keeps the call), so this object emits it.
void EmitFadeInFadeOutBaseCopy(const CFadeInFadeOutBase* p)
{
    CFadeInFadeOutBase copy(*p);
}
}
