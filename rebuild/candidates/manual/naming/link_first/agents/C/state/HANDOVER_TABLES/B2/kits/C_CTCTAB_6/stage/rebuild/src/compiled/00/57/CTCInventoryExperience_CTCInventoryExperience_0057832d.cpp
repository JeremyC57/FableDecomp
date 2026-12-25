// CTCInventoryExperience::CTCInventoryExperience(CThing*) -- builds the CTCInventoryBase and NHeroInformationScreens::CBase bases, stores both vtables, constructs the tutorial-sound / undo / upgradable maps, the primitive-handle and spend vectors and the slider-animator list, and clears the fade time, mouse pointer and the rebuild / undo / opened flags
// Leaf: ??0CTCInventoryExperience@@QAE@AAVCThing@@@Z
// Naming (NF456, r454b): the constructor takes `CThing&`, ??0CTCInventoryExperience@@QAE@AAVCThing@@@Z as both PDB name sets spell it (was ??0CTCInventoryExperience@@QAE@PAVCThing@@@Z); a reference passes the same pointer, so the object is unchanged.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057832D, 322 bytes, `ret 4`. Size TU (`#pragma optimize("s", on)`); the frame pointer
//   comes without `optimize("y", off)` now (DEF40: the list's default allocator argument lives in the argument slot, `lea eax,[ebp+0Bh]`). Vtables 0x0124F11C (primary) and 0x0124F108 (NHeroInformationScreens::CBase at +0x130).
// Callees: CTCInventoryBase::CTCInventoryBase(CThing*) @ 0x005BFF07, NHeroInformationScreens::CBase::CBase @ 0x0066E734
//   (as the landed sibling ctor CTCInventoryStats 0x005CD2A6), the STLport map default ctors @ 0x00579B0A / 0x0057A0E8 /
//   0x0057A106 / 0x0057986E / 0x00579842 (manifest "CDisplayManager::CopyBackBufferToTexture" is propagated) and the
//   list ctor list(const allocator_type&) @ 0x005792BF (manifest "CircularListInitialize").
// Shape: bases, the two vtable stores, the members in declaration order (vectors zeroed inline through ebx); the vector
//   ctor is STLport's (`_Vector_base` + `_STLP_alloc_proxy` end-of-storage built from the allocator) -- with three plain
//   zeroing initialisers the next map ctor's `lea ecx` is scheduled ahead of the last vector's stores; the allocator
//   has a user ctor (else the list's default-argument temporary is zeroed with `stosb`); the three
//   flags DestroyEverything, CreateBecauseOfUndo, OpenedExperienceSpending are cleared in the body, in that order.
// Layout: Ego_r.pdb member order with the retail 12-byte STLport maps/vectors and the 4-byte list (Animators +0x1A4 and
//   AnimIt +0x1A8 as read by GlobalUpdate 0x0056FC5D; the spend vectors +0x1E0/+0x1EC/+0x1F8 as the landed
//   UpdateExperienceSpendLevelUp 0x005721FA).
// The five maps and the list have their Ego_r.pdb member types; their constructors are calls here, so each is an explicit-specialization declaration.
// The constructor keeps retail's frame without `#pragma optimize("y", off)`, and the deleting destructor beside the table is frameless as at 0x0057A28B.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDEVENT
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDINFO
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_MENULIST
#define FABLE_RETAIL_VT_CTCINVENTORYEXPERIENCE
#include "rebuild_abi.h"
#include "engine/EHeroTrainableStatType.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CTCInventoryExperience.h"
template<> std::map<CCharString, unsigned long>::map();                                        // 0x00579B0A
template<> std::map<EHeroTrainableStatType, SExpSpendUndo>::map();                             // 0x0057A0E8
template<> std::map<EHeroAbility, SExpSpendUndo>::map();                                       // 0x0057A106
template<> std::map<EHeroTrainableStatType, NUISystem::CComponent*>::map();                    // 0x0057986E
template<> std::map<EHeroAbility, NUISystem::CComponent*>::map();                              // 0x00579842
template<> std::list<CSliderAnimator>::list(const std::allocator<CSliderAnimator>&);           // 0x005792BF
#pragma optimize("s", on)

CTCInventoryExperience::CTCInventoryExperience(CThing& thing)
    : CTCInventoryBase(thing), AccumFadeTime(0.0f), PMousePointer(0)
{
    DestroyEverything = false;
    CreateBecauseOfUndo = false;
    OpenedExperienceSpending = false;
}
