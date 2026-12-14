//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Layout: CParentDefClassBase is the retail def chain from the shared headers (FABLE_RETAIL_DEF_CLASS_BASE opt-in:
//   vtable 0x01230CBC, 0x39 bytes packed; ctor 0x00430370, ~CParentDefClassBase 0x00430300, copy 0x0046EE98,
//   operator= 0x00431ED0).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/007d75a0/respell/004ec0d4 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
