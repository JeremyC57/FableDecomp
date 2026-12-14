// Leaf: ?Reset@?$CCountedPointer@VCCreatureActionBase@@@@QAEXPAVCCreatureActionBase@@@Z
// Flags: /O2 /Oy /W3
// Match the type used by 00668610. Deleting through a forward declaration
// discarded the virtual destructor call in this TU's selectable DeleteData.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "engine/CCreatureActionBase.h"
#include "engine/CCountedPointer.h"
template void CCountedPointer<CCreatureActionBase>::Reset(CCreatureActionBase*);
