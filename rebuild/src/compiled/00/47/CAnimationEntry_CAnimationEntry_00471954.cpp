// Leaf: ??0CAnimationEntry@@QAE@ABV0@@Z
// public: __thiscall CAnimationEntry::CAnimationEntry(class CAnimationEntry const &)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00471954.
// Implicit: the class declares no copy constructor; the member copies are the compiler's (Components counts one reference more).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#include "engine/CAnimationEntry.h"
#pragma optimize("s", on)
namespace {
void EmitCAnimationEntryCopy(CAnimationEntry* place, const CAnimationEntry& other)   // emits the implicit copy constructor; not a retail function
{
    new (place) CAnimationEntry(other);
}
}
