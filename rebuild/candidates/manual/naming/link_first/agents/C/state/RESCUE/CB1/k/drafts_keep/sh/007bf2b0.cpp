// NThingShot::CTCShotDefinitionBase::~CTCShotDefinitionBase() -- the members in reverse order, then CTCBase
// Leaf: ??1CTCShotDefinitionBase@NThingShot@@UAE@XZ
// Retail: Fable.exe 0x007BF2B0, 153 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10, CTCBase::~CTCBase 0x00686830.
// The list of things hit is destroyed in place, as in Fable.exe; the object's own copy of the vector's destructor is not called.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionBase.h"
#include "engine/CThing.h"

NThingShot::CTCShotDefinitionBase::~CTCShotDefinitionBase()
{
}
