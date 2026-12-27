// CTCEmoteIcon::CTCEmoteIcon(CThing&) -- the component of a thing: nothing is shown yet
// Leaf: ??0CTCEmoteIcon@@AAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0071AFE0, 93 bytes, `ret 4`. Class table: 0x01265ABC (RTTI .?AVCTCEmoteIcon@@).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCBase::CTCBase 0x00686800, CWideString::CWideString 0x0099AED0, CBaseClass::CBaseClass 0x0099A2D0. The deleting destructor is the compiler's own; its row is this source.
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
#include "engine/CTCBase.h"
#include "engine/CTCEmoteIcon.h"

CTCEmoteIcon::CTCEmoteIcon(CThing& thing)
    : CTCBase(thing)
    , ActiveTimer(0)
    , EmoteIcon(0)
    , EmoteScale(0.0f)
    , EmoteType(EMOTE_TYPE_NULL)
    , EmotePriority(EMOTE_PRIORITY_NONE)
    , EmoteAlpha(0xFF)
    , Replaceable(true)
    , Enabled(true)
{
}
