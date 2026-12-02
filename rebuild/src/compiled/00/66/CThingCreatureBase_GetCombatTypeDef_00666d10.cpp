// CThingCreatureBase::GetCombatTypeDef() const -- the creature's combat type def by reference: the raw def out of the counted
//   CDefPointer that GetPCombatTypeDef returns; the temporary's destructor drops its reference
// Leaf: ?GetCombatTypeDef@CThingCreatureBase@@QBEABVCCombatTypeDef@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00666D10, 47 bytes, thiscall:
//   `push ecx ; push esi ; lea eax,[esp+4] ; push eax ; call GetPCombatTypeDef ; mov esi,[eax] ; ...release... ; mov eax,esi ; ret`.
// Names (wfn4 F-N2-10; was ?GetCombatTypeDef@CThingCreatureBase_Methods@@QAEPAVCDefPointeeBase@@XZ on a row-local model, one of six
//   spellings of 0x00666D10): Ego_r.pdb ?GetCombatTypeDef@CThingCreatureBase@@QBEABVCCombatTypeDef@@XZ (one PDB set; FableWin has the same
//   name at 0x01D9C6F0), declared by engine/CThingCreatureBase.h (FABLE_RETAIL_CTHINGCREATUREBASE_GETCOMBATTYPEDEF); the landed callers
//   0x006E8050 / 0x0097BDA0 already bind it. Callee GetPCombatTypeDef 0x00664D40 (its PDB self).
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_COMBATTYPE
#define FABLE_RETAIL_CTHINGCREATUREBASE_GETCOMBATTYPEDEF
#define FABLE_RETAIL_CCOMBATTYPEDEF
#include "fable_string.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCombatTypeDef.h"
const CCombatTypeDef& CThingCreatureBase::GetCombatTypeDef() const
{
    return *GetPCombatTypeDef();
}
