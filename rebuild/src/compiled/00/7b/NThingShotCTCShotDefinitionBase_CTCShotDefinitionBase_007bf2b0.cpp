// NThingShot::CTCShotDefinitionBase::~CTCShotDefinitionBase() -- the members in reverse order, then CTCBase
// Leaf: ??1CTCShotDefinitionBase@NThingShot@@UAE@XZ
// Retail: Fable.exe 0x007BF2B0, 153 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10, CTCBase::~CTCBase 0x00686830.
// The list of things hit is destroyed in place, as in Fable.exe; the object's own copy of the vector's destructor is not called.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL                // for the copy of the vector's destructor in this object: it calls 0x004DA5A1, as 0x004DF88A does
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE_FASTCALL
#include "engine/NThingShot_CTCShotDefinitionBase.h"
#include "engine/CThing.h"

NThingShot::CTCShotDefinitionBase::~CTCShotDefinitionBase()
{
}

#pragma optimize("s", on)   // the members of class templates take the setting at the end of the file: their homes 0x004DF88A and 0x004DA5A1 are compiled for size
