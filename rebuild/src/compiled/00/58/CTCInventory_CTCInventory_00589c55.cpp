// CTCInventory::~CTCInventory() -- drop the cached defs and close the PC inventory screen, then destroy the members in reverse order and both bases
// Leaf: ??1CTCInventory@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00589C55, length 219 bytes; size TU (`pop ecx` after free). Called only by the deleting
//   destructor 0x00594CD2 (slot 0 of CTCInventory's vftable 0x01250DE4). Stores the two vftables 0x01250DE4 / 0x01250DD0, calls
//   CTCInventoryItem::ClearCachedDefs 0x005D9320 and ClosePCInventory(false) 0x00587847, then the members in reverse order: the map
//   trees' ~_Rb_tree 0x00593AC7 (AssignedIcons +0x208, ItemsMenuEntries +0x1FC), the three opinion vector<long>s freed inline, the
//   primitive-handle vectors' ~vector 0x00440C40 (+0x184 / +0x178 / +0x16C), ContextSensitiveFadeTimes / ContextSensitiveItems /
//   QuickAccessItems freed inline, EditBoxes' ~_List_base 0x005931F5 (+0x144); restores CBase's table 0x0123A3E0 and tail-jumps to
//   NInventory::CTCInventoryBase::~CTCInventoryBase 0x005C00A0.
// Port (agent DEF57, 2026-12-08, T3 nf334 0x00589C55 class port; PRIORITY def57): onto engine/CTCInventory.h's complete class
//   (FABLE_RETAIL_CTCINVENTORY_ORIGINAL_COMPLETE_CLASS_PASS22, Ego_r.pdb member types on stlport/fable_containers.h / fable_map.h), with
//   NInventory_CTCInventoryBase.h (_VTABLE, _LIFETIMES: ~CTCInventoryBase out of line; _ONINITIALACTIVATE: the base's slot-6 override
//   0x005BD1EB, so the emitted primary vftable 0x01250DE4 names it there) and NHeroInformationScreens_CBase.h (_PASS22_DTOR: the inline
//   FableWin ~CBase; its 4-slot table 0x0123A3E0), the landed 0x005F3CFE / 0x005CD2FE destructor form. The member destructors are the compiler's: the maps'
//   implicit ~map calls the out-of-line ~_Rb_tree (FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY), the list's ~list the out-of-line ~_List_base
//   (clear 0x00592BA7 out of line, FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE), vector<long> / vector<CFadeInFadeOutBase> expand
//   (`if (start) free(start)`), and vector<CEnginePrimitiveHandle>'s an explicit-specialization declaration (retail keeps that /O2 body
//   out of line at 0x00440C40, so this TU emits no copy of it).
// Names: Ego_r.pdb + FableWin.pdb ??1CTCInventory@@UAE@XZ (public virtual); ?ClearCachedDefs@CTCInventoryItem@@SIXXZ (both PDBs, public
//   static __fastcall: no `this`, so the retail call follows the vftable stores with no ecx load; opt-in FABLE_RETAIL_CTCINVENTORYITEM_CLEARCACHEDDEFS).
//   Was a row-local model binding the made-up ??1CComponentByLongMap@@QAE@XZ / ??1CEditBoxList@@QAE@XZ / ??1CRetailHandleVector@@QAE@XZ /
//   ?ClearCachedDefs_005d9320@CTCInventory@@QAEXXZ.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYBASE_LIFETIMES
#define FABLE_RETAIL_CTCINVENTORYBASE_ONINITIALACTIVATE
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_PASS22_DTOR
#define FABLE_RETAIL_CTCINVENTORY_ORIGINAL_COMPLETE_CLASS_PASS22
#define FABLE_RETAIL_CTCINVENTORY_IMPLICIT_GENERATED_SPECIALS_PASS22
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_CLEARCACHEDDEFS
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#pragma optimize("s", on)
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInventory.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CFadeInFadeOutBase.h"
#include "engine/CTCInventoryItem.h"
template<> std::vector<CEnginePrimitiveHandle>::~vector();   // 0x00440C40

CTCInventory::~CTCInventory()
{
    CTCInventoryItem::ClearCachedDefs();
    ClosePCInventory(false);
}
