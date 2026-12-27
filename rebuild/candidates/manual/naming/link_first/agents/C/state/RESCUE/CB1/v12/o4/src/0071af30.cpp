// CTCEmoteIcon::FrameUpdate() -- counts the timer down (-1 is for ever); at 0 the primitive goes
// Leaf: ?FrameUpdate@CTCEmoteIcon@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0071AF30, 94 bytes, slot 9 of the class table 0x01265ABC. CEnginePrimitiveHandle::Clear is expanded.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DATA
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_FORCEINLINE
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

void CTCEmoteIcon::FrameUpdate()
{
    if (ActiveTimer == -1)
        return;
    if (ActiveTimer != 0) {
        --ActiveTimer;
        return;
    }
    if (!PrimitiveHandle.IsNull()) {
        PrimitiveHandle.Clear();
        EmotePriority = EMOTE_PRIORITY_NONE;
    }
}
