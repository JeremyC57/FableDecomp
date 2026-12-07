// CTCInventoryAbilities::~CTCInventoryAbilities() -- the members destroyed in reverse order (the vectors' storage freed inline, the three
//   maps and the Abilities vector through their out-of-line destructors), then the NHeroInformationScreens::CBase subobject (its table
//   restored) and NInventory::CTCInventoryBase (tail jump to its destructor)
// Leaf: ??1CTCInventoryAbilities@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F3CFE, 200 bytes; size TU. Stores the two vftables 0x01256AD4 / 0x01256AC0, frees
//   ExpressionButtons +0x1C8 / ReceivedExpressionOrder +0x1BC, calls ~_Rb_tree 0x00579616 (AbilitiesMenuEntries +0x1AC, UnassignedIcons
//   +0x1A0) and 0x005F8FE6 (CategoriesLists +0x194), frees AssignedAbilitiesSave / AssignedAbilities / AbilityButtons, calls ~vector
//   0x005FA0E7 (Abilities +0x160), frees ReceivedAbilityOrder / ExperienceSpentOnAbilities, restores CBase's table 0x0123A3E0 and tail-jumps
//   to ~CTCInventoryBase 0x005C00A0.
// Port (agent DEF39, 2026-12-07, T3 nf334 / nf399): onto engine/CTCInventoryAbilities.h with the landed ctor 0x005F3BCF's opt-ins (Ego_r.pdb
//   member types: std::vector / CVectorMap / std::map on stlport/fable_containers.h / fable_map.h; the vftables emitted as that ctor emits them),
//   NInventory_CTCInventoryBase.h (_VTABLE, _LIFETIMES: ~CTCInventoryBase out of line) and NHeroInformationScreens_CBase.h (_PASS22_DTOR: the
//   inline FableWin ~CBase). The maps' destructors expand to the out-of-line ~_Rb_tree (FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY) and Abilities' an
//   explicit-specialization declaration (out of line at 0x005FA0E7). Was a row-local model binding the made-up ??1CAbilityComponentMap@@QAE@XZ /
//   ??1CSpellCategoryComponentMap@@QAE@XZ / ??1CHeroAbilityDefEntryVector@@QAE@XZ; the three targets are respelt in this run.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_PASS22_DTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYBASE_GLOBALUPDATE
#define FABLE_RETAIL_CTCINVENTORYBASE_LIFETIMES
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_MAGIC
#define FABLE_RETAIL_CTCINVENTORYABILITIES_LIFETIMES_PASS23
#define FABLE_RETAIL_CTCINVENTORYABILITIES_BUTTONS
#define FABLE_RETAIL_CTCINVENTORYABILITIES_ONSERIALISE
#define FABLE_RETAIL_CTCINVENTORYABILITIES_VSLOTS
#define FABLE_RETAIL_CTCINVENTORYABILITIES_VSLOTS3
#define FABLE_RETAIL_CTCINVENTORYABILITIES_HISCREEN
#define FABLE_RETAIL_CTCINVENTORYABILITIES_CTOR_VSLOTS
#include "rebuild_abi.h"
#include "engine/CDefPointer.h"
#include "stlport/fable_map.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInventoryAbilities.h"
#pragma optimize("s", on)
template<> std::vector<std::pair<long, CDefPointer<const CHeroAbilityDef> > >::~vector();   // 0x005FA0E7

CTCInventoryAbilities::~CTCInventoryAbilities()
{
}
