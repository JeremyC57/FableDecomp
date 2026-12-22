// NUISystem::CManager::GetIconsDef() -- retrieve UI definition through supplied or global manager.
// Leaf: ?GetIconsDef@CManager@NUISystem@@UAE?AV?$CDefPointer@VCUIIconsDef@NUISystem@@@@XZ
// Retail0041d98a length163. String ctor99EBF0/dtor99EAE0; class-array index9AD390; global44C6B0.
// Refcount base native destructor slot0/Delete const slot1; template erases pointee to this base.
// Name (NF227, 2026-11-22, q12582 / q12583): virtual -- slot 43 of NUISystem::CManager's vtable 0x01230134 (its only reference,
//   .rdata 0x012301E0; engine/NUISystem_CManager.h slot 43); Ego_r.pdb / FableWin.pdb / Ego_d.pdb
//   ?GetIconsDef@CManager@NUISystem@@UAE?AV?$CDefPointer@VCUIIconsDef@NUISystem@@@@XZ (public virtual). In-place respell of the existing
//   local CManager model, as its slot-42 sibling 0x0041D8E7 GetMiscThingsDef (agentNF16) and 0x0041E1CD SetMetaLayer (landing nf226):
//   the member becomes `virtual` and the vptr takes the first dword of the opaque UI state (m_pDefinitionManager stays +0x64). Was
//   ?GetIconsDef@CManager@NUISystem@@QAE?AV?$CDefPointer@VCUIIconsDef@NUISystem@@@@XZ (non-virtual), while the header vtable COMDAT of
//   0x0041E641 / 0x0041E3F6 binds the slot as UAE. No vtable is emitted (no constructor / destructor in the TU).
// B_STRONG_20 (2026-12-22): the row-local stand-ins the notes above mention are replaced by the shared headers; 0x0042B374 is called under the home row's own name.
// NUISystem::CManager::GetIconsDef: the UI_ICONS_DEF definition from the manager's own definition manager, else from the game's.
#pragma optimize("s", on)
#pragma optimize("y", off)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "engine/CDefPointer.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/NUISystem_CManager.h"

CDefPointer<NUISystem::CUIIconsDef> NUISystem::CManager::GetIconsDef()
{
    CDefPointer<const CUIIconsDef> icons;
    if (m_pDefinitionManager) {
        long index = m_pDefinitionManager->GetGlobalIndexFromClassIndex("UI_ICONS_DEF", 1);
        m_pDefinitionManager->GetDef(index, &icons);
    } else {
        long index = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex("UI_ICONS_DEF", 1);
        CGameDefinitionManager::Get().GetDef(index, &icons);
    }
    return icons;
}
