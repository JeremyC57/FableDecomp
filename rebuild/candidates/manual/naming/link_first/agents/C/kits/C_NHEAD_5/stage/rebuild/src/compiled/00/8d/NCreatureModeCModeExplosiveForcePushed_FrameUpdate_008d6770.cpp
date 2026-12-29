// NCreatureMode::CModeExplosiveForcePushed::FrameUpdate() -- the base class's frame update, nothing more
// Leaf: ?FrameUpdate@CModeExplosiveForcePushed@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D6770, slot 3 of the class table 0x012770B4: `jmp 0x0073AC50`.
// Name: Ego_r.pdb + FableWin.pdb. Callee: CTCCreatureModeManager::CModeBase::FrameUpdate @ 0x0073AC50 (?FrameUpdate@CModeBase@CTCCreatureModeManager@@UAEXXZ).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_CTOR
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CMODEEXPLOSIVEFORCEPUSHED_GETTYPE_UNSIGNED_LONG
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/NCreatureMode.h"
#include "engine/NCreatureMode_CModeExplosiveForcePushed.h"

void NCreatureMode::CModeExplosiveForcePushed::FrameUpdate()
{
    CModeBase::FrameUpdate();
}
