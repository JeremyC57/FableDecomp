// COpinionReactionMaskDef::GetSizeofClass() -- the size of the class, 0x48
// Leaf: ?GetSizeofClass@COpinionReactionMaskDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00456CFB, 4 bytes, compiled for size, plain `ret`; slot 20 of the class table 0x01233D84.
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
#pragma optimize("s", on)   // the compiler's own members of the class take the setting that holds here
#include "engine/COpinionReactionMaskDef.h"

unsigned long COpinionReactionMaskDef::GetSizeofClass()
{
    return sizeof(COpinionReactionMaskDef) - 4;
}
