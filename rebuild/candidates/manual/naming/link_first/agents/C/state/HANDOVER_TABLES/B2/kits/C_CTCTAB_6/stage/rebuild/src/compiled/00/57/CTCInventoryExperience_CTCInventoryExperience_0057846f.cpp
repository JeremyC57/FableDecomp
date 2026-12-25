// CTCInventoryExperience::~CTCInventoryExperience() -- deletes and erases every UI component, drops the yes/no box and viewport pointers, then destroys the members and both bases
// Leaf: ??1CTCInventoryExperience@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0057846F, 324 bytes, thiscall, no frame; ends `jmp 0x005C00A0`. Size TU: `pop ecx` after free.
// Identity (proven): the two vtable stores are CTCInventoryExperience's RTTI vtables (0x0124F11C primary, 0x0124F108 for the
//   NHeroInformationScreens::CBase subobject at +0x130, rtti_bases.tsv), the base store 0x0123A3E0 is CBase's own vtable (as
//   the landed sibling ~CTCInventoryClothing 0x005B7049), the tail jump is NInventory::CTCInventoryBase::~CTCInventoryBase
//   0x005C00A0, and the only caller is the scalar deleting destructor 0x0057A28B (call, `test [esp+8],1`, operator delete).
//   The member destructors walk Ego_r.pdb CTCInventoryExperience in reverse at the retail offsets of
//   engine/CTCInventoryExperience.h (TutorialsPlayed +0x248 ... TutorialSoundHandles +0x134).
// Callees: vector<NUISystem::CComponent*>::erase(iterator) 0x00485468, vector<CCharString>::~vector 0x00414EA0,
//   vector<CEnginePrimitiveHandle>::~vector 0x00440C40 (x6), the out-of-line _Rb_tree / _List_base destructors 0x00579616
//   (UpgradableAbilities), 0x005796AB (UpgradableStats), 0x005792DA (Animators), 0x00579FC1 (UndoableAbilityBuys), 0x00579FAA
//   (UndoableStatBuys), 0x0057988C (TutorialSoundHandles), free 0x00BFEA14, ~CTCInventoryBase 0x005C00A0.
// Label correction: catalogued as the gap label "CTCActionUseBuyOrSteal_Finalize".
// Layout: engine/CTCInventoryExperience.h is the flattened retail layout (no bases), so a local view carries the bases and
//   the PDB member names at the header's offsets. The POD vectors' `if (start) free(start)` is `__forceinline`, as the landed
//   ~CTCInventoryClothing.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_PASS22_DTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDEVENT
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDINFO
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_MENULIST
#define FABLE_RETAIL_VT_CTCINVENTORYEXPERIENCE
#include "rebuild_abi.h"
#include "engine/EHeroTrainableStatType.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CTCInventoryExperience.h"
template <> std::vector<CCharString>::~vector();                                               // 0x00414EA0
template <> std::vector<CEnginePrimitiveHandle>::~vector();                                    // 0x00440C40
template <> std::vector<NUISystem::CComponent*>::iterator std::vector<NUISystem::CComponent*>::erase(iterator position);   // 0x00485468
#pragma optimize("s", on)

CTCInventoryExperience::~CTCInventoryExperience()
{
    for (std::vector<NUISystem::CComponent*>::iterator it = Components.begin(); it != Components.end(); ) {
        delete *it;
        it = Components.erase(it);
    }
    pYesNo = 0;
    pViewport = 0;
    pTextViewport = 0;
}