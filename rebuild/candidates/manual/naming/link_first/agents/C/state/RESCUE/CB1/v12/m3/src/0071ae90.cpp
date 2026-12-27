// CTCEmoteIcon::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) -- draws the icon or the text while the timer runs, else the primitive goes
// Leaf: ?DrawPreparePrimitivesForRendering@CTCEmoteIcon@@UAEXABVCEnginePrimitivePrepareInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0071AE90, 147 bytes, `ret 4`, a slot of the class table 0x01265ABC. CEnginePrimitiveHandle::Clear is expanded.
// Callees: CPlayerGui::IsOpen 0x004374F0, CTCEmoteIcon::DrawEmoteTypeIcon 0x0071AD20, CTCEmoteIcon::DrawEmoteTypeText 0x0071AB20.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_ISOPEN_PASS26
#define FABLE_RETAIL_CTHING_LOADSINGLE
#define FABLE_RETAIL_CTHING_ISPLACED
#define FABLE_RETAIL_CTHING_DRAWABLE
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
#include "engine/CPlayerGui.h"
#include "engine/CTBaseSingletonNoDefaultAlloc.h"

void CTCEmoteIcon::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info)
{
    if (ActiveTimer != 0 && Enabled && CPlayerGui::Get().IsOpen() && ParentThing->DrawIsDrawable()) {
        if (EmoteType == EMOTE_TYPE_ICON) {
            DrawEmoteTypeIcon(info);
            return;
        }
        if (EmoteType == EMOTE_TYPE_TEXT) {
            DrawEmoteTypeText(info);
            return;
        }
    }
    PrimitiveHandle.Clear();
}
