// Leaf: ??1CEntityScriptBase@@UAE@XZ
// Flags: /O2 /Oy /W3
// Inline-budget: the complete entity destructor remains a call in deleting slot zero.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#include "engine/CCountedPointer.h"
#include "engine/CEntityScriptBase.h"

inline CScriptThing::~CScriptThing() {}

#ifdef _MSC_VER
__declspec(noinline)
#endif
CEntityScriptBase::~CEntityScriptBase()
{
}
