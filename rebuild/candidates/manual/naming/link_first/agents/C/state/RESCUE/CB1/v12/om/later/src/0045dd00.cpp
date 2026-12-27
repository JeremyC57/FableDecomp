// COpinionReactionMaskDef::Copy(const CDefClassBase*) -- assigns another definition of the same class
// Leaf: ?Copy@COpinionReactionMaskDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045DD00, 5 bytes, a `jmp` to operator= 0x0045DD05; slot 19 of the class table 0x01233D84.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_OPINION_REACTION_MASK_PASS29
#define FABLE_RETAIL_COPINIONREACTIONMASKDEF_DEF_OVERRIDES
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "engine/CParentDefClassBase.h"
#include "engine/EOpinionReactionType.h"
#include "stlport/fable_map.h"
#pragma optimize("s", on)   // operator=, which the compiler makes, takes the setting that holds here: for size
#include "engine/COpinionReactionMaskDef.h"
#pragma optimize("", on)   // Copy has the alignment 16 of a function compiled for speed; the bytes are the same

void COpinionReactionMaskDef::Copy(const CDefClassBase* other)
{
    *this = *static_cast<const COpinionReactionMaskDef*>(other);
}
