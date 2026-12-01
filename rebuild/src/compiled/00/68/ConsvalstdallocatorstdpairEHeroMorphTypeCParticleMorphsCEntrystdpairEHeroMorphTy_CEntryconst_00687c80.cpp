// CInputProcessGameBase::IsEventQuickAccessItemButton(const CInputEvent& event, long& item_index) const -- forward to the game player
// interface (+0x24): is the event one of the quick-access item buttons, and which
// Leaf: ?IsEventQuickAccessItemButton@CInputProcessGameBase@@IBE_NABVCInputEvent@@AAJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00687C80, 8 bytes: `mov ecx,[ecx+24h] ; jmp 0x00446000` (VC7.1 tail-calls a forward whose
//   two stack arguments are passed through unchanged, so the caller's `ret 8` frame is reused).
// Identity (WN1C wfn1, 2026-12-01): Ego_r.pdb / FableWin.pdb ?IsEventQuickAccessItemButton@CInputProcessGameBase@@IBE_NABVCInputEvent@@AAJ@Z
//   (protected const), the spelling the landed caller 0x0068E510 (CInputProcessQuickAccessItems::ProcessInput) binds at this address;
//   declared by engine/CInputProcessGameBase.h FABLE_RETAIL_INPUTPROCESS_QUICKACCESS_PASS26. The neighbour 0x00687C90
//   IsOtherQuickAccessItemButtonHeld is the same family of forwards. Was the stand-in ?Run@T@@QAEXXZ (`void` member, no arguments).
// Callee: CGamePlayerInterface::IsEventQuickAccessItemButton @ 0x00446000, Ego_r.pdb self ?IsEventQuickAccessItemButton@CGamePlayerInterface@@QBE_NABVCInputEvent@@AAJ@Z
//   (engine/CGamePlayerInterface.h, retail class view FABLE_RETAIL_EXPRESSION_FRAME); was the stand-in ?Run_00446000@Sub@@QAEXXZ.
// Retail class views as the landed caller 0x0068E510 sets them (the CGamePlayerInterface view needs the retail def / string chain).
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

bool CInputProcessGameBase::IsEventQuickAccessItemButton(const CInputEvent& event, long& item_index) const
{
    return PGamePlayerInterface->IsEventQuickAccessItemButton(event, item_index);
}
