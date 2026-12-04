// Leaf: ?StatGetClassTypeName@CTCTavernBar@@SI?AVCCharString@@XZ
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CTCTAVERNBAR_INLINE_CLASS_NAME
#include "fable_string.h"
#include "engine/CTCTavernBar.h"

namespace {
// Fidelity: scaffolding, not retail: takes the address of the in-class StatGetClassTypeName so this object emits it out of line as a
// pick-any COMDAT (retail 0x004D518F is that out-of-line copy). Internal to this TU; never called.
CCharString (__fastcall* ReferenceStatGetClassTypeName())()
{
    return &CTCTavernBar::StatGetClassTypeName;
}
}
