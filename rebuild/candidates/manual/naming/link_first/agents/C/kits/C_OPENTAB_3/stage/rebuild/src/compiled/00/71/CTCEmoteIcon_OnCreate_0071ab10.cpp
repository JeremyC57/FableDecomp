// CTCEmoteIcon::OnCreate() -- no emote is shown yet
// Leaf: ?OnCreate@CTCEmoteIcon@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0071AB10, 15 bytes, slot 5 of the class table 0x01265ABC.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CTCEMOTEICON_LIFETIME
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCEmoteIcon.h"

void CTCEmoteIcon::OnCreate()
{
    ActiveTimer = 0;
    EmoteType = EMOTE_TYPE_NULL;
}
