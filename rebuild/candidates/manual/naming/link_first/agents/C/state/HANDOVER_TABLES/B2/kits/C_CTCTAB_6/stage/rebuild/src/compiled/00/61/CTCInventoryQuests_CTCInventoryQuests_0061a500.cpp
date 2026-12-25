// CTCInventoryQuests::~CTCInventoryQuests() -- deletes every UI component and clears the list, then destroys the members (quest-card primitives and items, the available-quest map, the displayed quests) and both bases
// Leaf: ??1CTCInventoryQuests@@UAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0061A500, 344 bytes, thiscall, no frame; ends `jmp 0x005C00A0`. Speed TU (`add esp, 4`).
// Identity (proven): the two vtable stores are CTCInventoryQuests's RTTI vtables (0x012585B4 primary, 0x012585A0 for the
//   NHeroInformationScreens::CBase subobject at +0x130 -- the stores of the landed-label ctor 0x0061A420), the base store
//   0x0123A3E0 is CBase's own vtable, the tail jump is NInventory::CTCInventoryBase::~CTCInventoryBase 0x005C00A0, and slot 0
//   of vtable 0x012585B4 is the scalar deleting destructor 0x00625090 whose call is this body. The members follow Ego_r.pdb
//   CTCInventoryQuests in reverse at the retail offsets (base 0x130 + CBase vptr, 12-byte STLport containers; operator
//   new(0x188) in CTCInventoryQuests::Alloc 0x004D30A8 is the retail sizeof).
// Callees: memmove 0x00BFEAE6 (Components.clear(), STLport __copy_trivial), _Rb_tree<CThing*, ...>::_M_erase 0x00623560,
//   ~CWideString 0x0099B510 (CQuestCardItem::ItemText), free 0x00BFEA14, ~CTCInventoryBase 0x005C00A0; the element
//   destructors of CEnginePrimitiveHandle / CIntelligentPointer<CThing> are virtual calls through slot 0.
// Label correction: catalogued as "CEngine::OnPreDeviceReset".
// Layout: engine/CTCInventoryQuests.h.
// Name fix (agentNF23): STLport 4.6 declares _Rb_tree::_M_erase private (mangled AAE, the landed _M_erase row's own spelling, queue land1011da); was public (QAE).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_PASS22_DTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CTCINVENTORYQUESTS_MEMBERS
#define FABLE_RETAIL_CTCINVENTORYQUESTS_QUESTLIST
#define FABLE_RETAIL_VT_CTCINVENTORYQUESTS
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NUISystem_CComponent.h"
#include "engine/CTCInventoryQuests.h"

CTCInventoryQuests::~CTCInventoryQuests()
{
    for (unsigned long i = 0; i < Components.size(); ++i)
        delete Components[i];
    Components.clear();
}