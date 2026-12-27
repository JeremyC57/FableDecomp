// CTCEmoteIcon::SetEmoteText(EEmotePriority, const CWideString&, float, float) -- shows a text unless a more important emote is up; an empty text ends the emote
// Leaf: ?SetEmoteText@CTCEmoteIcon@@QAEXW4EEmotePriority@1@ABVCWideString@@MM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0071AC70, 162 bytes, thiscall, `ret 10h`. CEnginePrimitiveHandle::Clear is expanded.
// Callees: CWideString::operator!= 0x0099B150, the two CWideString::operator= 0x0099B7D0 0x0099B800, SetActiveTimer 0x0071AA50.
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

void CTCEmoteIcon::SetEmoteText(EEmotePriority priority, const CWideString& text, float activeTime, float scale)
{
    if (priority <= EmotePriority) {
        if (text != L"") {
            EmotePriority = priority;
            EmoteText = text;
            EmoteType = EMOTE_TYPE_TEXT;
            EmoteScale = scale;
            if (!PrimitiveHandle.IsNull())
                PrimitiveHandle.Clear();
            SetActiveTimer(activeTime);
        } else {
            EmotePriority = EMOTE_PRIORITY_NONE;
            EmoteText = L"";
            SetActiveTimer(0.0f);
        }
    }
}
