// CSpecialAbilitiesThunderLightningStormDef::CSpecialAbilitiesThunderLightningStormDef() -- the CParentDefClassBase base, this def's vtable, and its CDefString members unset (TablePos -1)
// Leaf: ??0CSpecialAbilitiesThunderLightningStormDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00457F73, 26 bytes.
// Name: Ego_r.pdb 0x0046256F, FableWin.pdb 0x01946F4B. It stores the class table 0x01234814 (RTTI name CSpecialAbilitiesThunderLightningStormDef).
// Class: engine/CSpecialAbilitiesThunderLightningStormDef.h with the members and the virtual functions of the PDB class record, on the switches of Alloc 0x0046063C, so the table this unit writes has all 25 slots of Fable.exe.
// Shape: the definition modules are compiled for size; the pragma stands behind the includes, so that inline functions of the headers keep the command line's setting.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSPECIALABILITIESTHUNDERLIGHTNINGSTORMDEF_IMPLICIT_DTOR
#include "fable_string.h"
#include "engine/CSpecialAbilitiesThunderLightningStormDef.h"
#pragma optimize("s", on)

namespace {   // Fidelity: scaffolding, not retail
// Never called: makes the compiler expand the destructor of the class in the deleting destructor 0x00458017, as Fable.exe does.
void KillOne(CSpecialAbilitiesThunderLightningStormDef* p) { p->CSpecialAbilitiesThunderLightningStormDef::~CSpecialAbilitiesThunderLightningStormDef(); }
}

inline CSpecialAbilitiesThunderLightningStormDef::CSpecialAbilitiesThunderLightningStormDef()
{
}

namespace {   // Fidelity: scaffolding, not retail
// Inline-budget: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
#pragma inline_depth(0)
void* ReferenceConstructor() { return new CSpecialAbilitiesThunderLightningStormDef(); }
#pragma inline_depth()
}
