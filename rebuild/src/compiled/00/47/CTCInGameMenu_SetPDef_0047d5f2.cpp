// CTCInGameMenu::SetPDef(long globalDefIndex) -- remembers the definition's global index and resolves the inventory definition pointer through the game definition manager
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0047D5F2, length 27 bytes.
// Callees: CTCBase::GetDefinitionManager() const 0x006869D0, CDefinitionManager::GetDef<CInventoryDef>(long,
//          CDefPointer<const CInventoryDef>*) const 0x0048591C (manifest label names the template
//          instance after CSpecialAbilitiesDrunkennessDef: one body serves every 4-byte CDefPointer).
// Ego_r PDB: ?SetPDef@CTCInGameMenu@@QAEXJ@Z. engine/CTCInGameMenu.h: PDef (CDefPointer<const
// CInventoryDef>, its single Object word) +0x10, GlobalDefIndex +0x14.
// Shape: the GetDef arguments (`lea edx,[ecx+10h]` and the index) are pushed before the
// GetDefinitionManager call that yields GetDef's `this`; the index store is scheduled between the
// pushes and the call; GetDef's bool result is dropped (`call ; ret 4`, no tail jump because the
// argument counts differ).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0047d5f2 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?SetPDef@CTCInGameMenu@@QAEXJ@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCINGAMEMENU
#define FABLE_RETAIL_CTCINGAMEMENU_SAVELOAD
#define FABLE_RETAIL_CTCINGAMEMENU_VIDEODIALOGS
#define FABLE_RETAIL_CTCINGAMEMENU_SAVEGAME
#define FABLE_RETAIL_CTCINGAMEMENU_OPENMENU
#define FABLE_RETAIL_CTCINGAMEMENU_VSLOTS
#define FABLE_RETAIL_MENU_CLEANUP_PASS33
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CWIDESTRING
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInGameMenu.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CList.h"
#include "engine/CGameDefinitionManager.h"

#pragma optimize("s", on)
void CTCInGameMenu::SetPDef(long index)
{
    GlobalDefIndex = index;
    GetDefinitionManager().GetDef(index, &PDef);
}
