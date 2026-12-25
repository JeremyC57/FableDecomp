// CTCInventoryQuests::CTCInventoryQuests(CThing& thing) -- the quest-card inventory screen: inventory and hero-information-screen bases, empty primitive/card/display lists and quest map, inventory-screen, activatable, test-mode and show-all flags on, test indices 0, no previous screen (-1)
// Leaf: ??0CTCInventoryQuests@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0061A420, 221 bytes (`ret 4`; PDB ??0CTCInventoryQuests@@QAE@AAVCThing@@@Z). The catalog
//   row says "CTCOpinionSource::CTCOpinionSource" (propagated): the stored vtables are CTCInventoryQuests' (0x012585B4 primary,
//   0x012585A0 at +0x130, rtti-vtables.tsv) and the members match the PDB CTCInventoryQuests layout.
// Callees: NInventory::CTCInventoryBase::CTCInventoryBase(CThing&) @ 0x005BFF07, NHeroInformationScreens::CBase::CBase() @ 0x0066E734
//   (the secondary base, as in GetScreenName 0x0061A220), malloc @ 0x00BFEA0E (the quest map's 0x18-byte header node).
// Layout: Ego_r.pdb CTCInventoryQuests with the retail CTCInventoryBase at 0x130 (PDB 0x148) and 12-byte STLport containers:
//   InventoryQuestCardSelectPrimitiveHandles +0x134, QuestCardItemList +0x140, IsGuildValid/InventoryScreen +0x14c/+0x14d,
//   QuestCardCount +0x150, Teleport..ActiveTestQuestMode +0x154..+0x157, TestQuestSelectedIndex +0x158, TestQuestTopIndex +0x15c,
//   TestQuestShowAll +0x160, TestQuestListSize +0x164, PreviousScreenType +0x168, AvailableQuests +0x16c, DisplayQuests +0x178,
//   AccumFadeTime +0x184. IsGuildValid, QuestCardCount, EnableQuestCardListInitialise and TestQuestListSize stay uninitialised.
// Shape: the STLport `_Vector_base` / `_Rb_tree_base` + `_Rb_tree` constructors expanded; every scalar is an initialiser and
//   lands after both vtable stores; the zeros share ebx, the trues one `mov al,1`.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCINVENTORYQUESTS_MEMBERS
#define FABLE_RETAIL_CTCINVENTORYQUESTS_QUESTLIST
#define FABLE_RETAIL_VT_CTCINVENTORYQUESTS
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CTCInventoryQuests.h"

CTCInventoryQuests::CTCInventoryQuests(CThing& thing)
    : CTCInventoryBase(thing), InventoryScreen(true), Teleport(false), QuestCardActivatable(true), ActiveTestQuestMode(true),
      TestQuestSelectedIndex(0), TestQuestTopIndex(0), TestQuestShowAll(true), PreviousScreenType(NHeroInformationScreens::NULL_SCREEN_TYPE), AccumFadeTime(0)
{
}
