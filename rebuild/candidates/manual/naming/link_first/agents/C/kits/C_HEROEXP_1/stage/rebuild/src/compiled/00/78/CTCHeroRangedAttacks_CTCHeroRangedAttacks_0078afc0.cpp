// CTCHeroRangedAttacks::~CTCHeroRangedAttacks() -- releases the combat definition, then the base class
// Leaf: ??1CTCHeroRangedAttacks@@UAE@XZ
// Flags: /O2 /Oy /W3 /Oa
// Retail: Fable.exe (TLC, VC7.1) @ 0x0078AFC0, 35 bytes, thiscall, `jmp` at the end.
// Name: FableWin.pdb and Ego_d.pdb.
// Calls: ~CTCBase 0x00686830. No class table is stored, so the class declares no destructor: the compiler writes it.
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHERORANGEDATTACKS_IMPLICIT_DTOR
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroRangedAttacks.h"

// Fidelity: scaffolding, not retail: a destruction by name makes the compiler write the destructor out.
void DestroyOne(CTCHeroRangedAttacks* object)
{
    object->CTCHeroRangedAttacks::~CTCHeroRangedAttacks();
}
