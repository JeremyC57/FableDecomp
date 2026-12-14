// NUISystem::CRedefinerList::BuildKeyList() -- rebuild the control-redefinition list from the profile's assigned inputs, re-lay the visible rows and the undefined warning, then refresh three sound-system categories
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00557000, length 123 bytes.
// Sound manager (agentSND2, 2026-11-10): PSoundManager is the shared engine/CASoundManager.h one; the local CSoundSystem model is gone and its slots carry the header names (RefreshCategory -> SetGainFader slot 46).
// Callees: CRedefinerList::ClearList @ 0x005567B0, CTBaseSingleton<CUserProfileManager>::Get @ 0x0040D2A0 (static),
// CUserProfileManager::GetAssignedInputsPassive @ 0x004088E0, CRedefinerList::GenerateListItems(const vector&)
// @ 0x00556A40 (catalog name; it rebuilds the rows from the inputs), CScrollableList::UpdateVisibleList(float, float)
// @ 0x00555A90 (the base list, `this` at offset 0), CRedefinerList::UpdateUndefinedWarning(float) @ 0x00556810;
// the sound-system global @ 0x013B8394 (as in the landed CThingSoundEmitter rows), its vtable slot 46 (+0xb8) called
// with category flags 0x10, 0x80, 0x40.
// Shape: straight-line; `this` is dead before the global test (esi popped there); each virtual call re-reads the
// global (the call may change it).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   0x00556810
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00557000 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?BuildKeyList@CRedefinerList@NUISystem@@IAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_REDEFINER_KEY_LIST_PASS33
#define FABLE_RETAIL_CSCROLLABLELIST_VISIBLELIST
#define FABLE_RETAIL_REDEFINER_LIST_GENERATE_PASS29
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CONST_FRONT
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CUSERPROFILEMANAGER_RESETASSIGNEDINPUTS
#define FABLE_RETAIL_CONTROL_SCHEME_PASS32
#define FABLE_RETAIL_CUSERPROFILEMANAGER_PASSIVEINPUTS
#include "engine/CUserProfileManager.h"
#include "engine/NUISystem_CUIDef.h"
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CKeyRedefiner.h"
#include "engine/NUISystem_CRedefinerList.h"
#include "engine/CASoundManager.h"

void NUISystem::CRedefinerList::BuildKeyList()
{
    ClearList();
    GenerateListItems(CUserProfileManager::Get().GetAssignedInputsPassive());
    UpdateVisibleList(0.0f, 0.2f);
    UpdateUndefinedWarning(0.2f);
    if (PSoundManager) {
        PSoundManager->SetGainFader(0x10, 0, 0);
        PSoundManager->SetGainFader(0x80, 0, 0);
        PSoundManager->SetGainFader(0x40, 0, 0);
    }
}
