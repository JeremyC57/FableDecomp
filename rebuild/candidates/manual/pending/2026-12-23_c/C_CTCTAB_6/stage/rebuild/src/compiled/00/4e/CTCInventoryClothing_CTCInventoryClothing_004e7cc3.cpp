// CTCInventoryClothing::CTCInventoryClothing(CThing& thing) -- construct the clothing inventory: the inventory base, the listener base at +0x130, the menu-entry vector, the three maps, and the mannequin / list members
// Leaf: ??0CTCInventoryClothing@@QAE@AAVCThing@@@Z
// Naming (NF455, r454b): the constructor takes `CThing&`, ??0CTCInventoryClothing@@QAE@AAVCThing@@@Z as both PDB name sets spell it (was ??0CTCInventoryClothing@@QAE@PAVCThing@@@Z); a reference passes the same pointer, so the object is unchanged.
// Port (agent DEF37, 2026-12-07, R36-1 / T3 nf303 entry 65): the secondary base at +0x130 is NHeroInformationScreens::CBase from
//   engine/NHeroInformationScreens_CBase.h (Ego_r.pdb + FableWin.pdb; RTTI / Ego_d PUB32 ??_7CTCInventoryClothing@@6BCBase@NHeroInformationScreens@@@),
//   with the class's three / four CBase overrides in their PDB spellings, so the ctor calls ??0CBase@NHeroInformationScreens@@QAE@XZ and
//   emits the secondary vftable under its retail name.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E7CC3, length 120 bytes, `ret 4`.
// Label correction: the catalog row says "CTCHero::CTCHero", but the vtable stores are CTCInventoryClothing's (primary
// 0x0124356C, the secondary listener side 0x01243558 at +0x130; rtti-vtables.tsv).
// Callees: CTCInventoryBase::CTCInventoryBase(CThing*) @ 0x005BFF07, the secondary base ctor @ 0x0066E734 (manifest "CBase::CBase"),
// the out-of-line STLport map ctors @ 0x004DF7FF (CurrentClothingSelected), 0x004E76DF (MorphPrimitiveHandles) and 0x004DF81D
// (ClothingItemMap) (all three labelled "CopyBackBufferToTexture", propagated).
// Layout: PDB CTCInventoryClothing (0x198) with retail 12-byte STLport containers (0x170): listener base +0x130,
// ClothingMenuEntries +0x134, CurrentClothingSelected +0x140, MorphPrimitiveHandles +0x14C, PMannequin +0x158, UseMannequin
// +0x15C, LoadedFromSaveGame +0x15D, ClothingItemMap +0x160, ClothingList +0x16C.
// Size-optimised TU (`#pragma optimize("s", on)`: `push dword ptr [esp+10h]`, unaligned address).
// Shape: initialiser list in declaration order; the vector is the STLport _Vector_base with an _STLP_alloc_proxy
// end-of-storage member (three plain pointers schedule the last zero store before the map's `lea`); the vector zero words share ebx with the later zero members.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
// The class with its members and every virtual function (the order is that of the base class).
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_CALCULATE
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_SCREEN
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_LISTS
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_MENUENTRIES
#define FABLE_RETAIL_CLOTHING_LIFETIME_PASS33
#define FABLE_RETAIL_CLOTHING_MANNEQUIN_DRAW
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_PROCESSBUTTONARELEASED
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_ACTIVATE
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_SELECT
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_GLOBALUPDATE
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_VSLOTS
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_HISCREEN
class CEnginePrimitivePrepareInfo;
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CTCInventoryClothing.h"
template <> std::map<EClothingSuitPart, long>::map();                                // 0x004DF7FF
template <> std::map<long, CEnginePrimitiveHandle>::map();                           // 0x004E76DF
template <> std::map<NUISystem::CComponent*, long>::map();                           // 0x004DF81D
#pragma optimize("s", on)

CTCInventoryClothing::CTCInventoryClothing(CThing& thing)
    : CTCInventoryBase(thing), PMannequin(0), UseMannequin(false), LoadedFromSaveGame(false), ClothingList(0)
{
}
