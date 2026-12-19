// CInputProcessGameBase::IsEventContextSensitiveItemButton -- LF1 link-first respell (group 1)
// Leaf: ?IsEventContextSensitiveItemButton@CInputProcessGameBase@@IBE_NABVCInputEvent@@AAJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00687CE0
// Name (LF1 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb protected const CInputProcessGameBase forwarder to PGamePlayerInterface +0x24 (`mov ecx,[ecx+24h] ; jmp` the CGamePlayerInterface method of the same name); engine/CInputProcessGameBase.h declares it; Ego_r 0x006B2D80 / 0x006B2DF0 in retail order.
//   Was the stand-in `Run` (made-up T view).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_INPUTPROCESS_QUICKACCESS_PASS26
#include "fable_string.h"
#include "engine/EGameAction.h"
#include "engine/CInputEvent.h"
#include "engine/CInputProcessGameBase.h"
class CEnginePrimitivePrepareInfo;
#include "engine/CGamePlayerInterface.h"

bool CInputProcessGameBase::IsEventContextSensitiveItemButton(const CInputEvent& event, long& item_index) const
{
    return PGamePlayerInterface->IsEventContextSensitiveItemButton(event, item_index);
}
