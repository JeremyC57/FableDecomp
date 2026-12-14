// Leaf: ??_GCCardDef@@UAEPAXI@Z
// Flags: /O1 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CCardDef.h"
#include <new>
namespace {
// Reference a compiler-generated copy construction to emit the original one-slot
// deleting-destructor thunk. The private function is not a game entry point.
static void ConstructCard(void* destination, const CCardDef& original)
{
    new (destination) CCardDef(original);
}
typedef void (*Factory)(void*,const CCardDef&);
static Factory const& BuildCard=&ConstructCard;
}
