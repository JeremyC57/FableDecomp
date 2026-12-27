// CTCEmoteIcon::SetAsDrawable(bool) -- lets the primitive go when the emote is not drawn any more
// Leaf: ?SetAsDrawable@CTCEmoteIcon@@QAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0071AC20, 68 bytes, thiscall, `ret 4`. CEnginePrimitiveHandle::Clear is expanded.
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

void CTCEmoteIcon::SetAsDrawable(bool drawable)
{
    if (!drawable)
        PrimitiveHandle.Clear();
}
