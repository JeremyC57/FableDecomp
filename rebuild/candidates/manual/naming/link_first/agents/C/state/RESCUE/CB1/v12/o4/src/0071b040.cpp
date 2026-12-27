// CTCEmoteIcon::HandleMessage(const NTCMessages::CMessageBase&) -- message 1 lets the primitive go
// Leaf: ?HandleMessage@CTCEmoteIcon@@UAEXABVCMessageBase@NTCMessages@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0071B040, 83 bytes, `ret 4`, slot 27 of the class table 0x01265ABC. CEnginePrimitiveHandle::Clear is expanded.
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
#include "engine/NTCMessages_CMessageBase.h"

void CTCEmoteIcon::HandleMessage(const NTCMessages::CMessageBase& message)
{
    if (message.GetType() == 1 && !PrimitiveHandle.IsNull())
        PrimitiveHandle.Clear();
}
