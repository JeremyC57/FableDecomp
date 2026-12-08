// CTCInventory::CTCInventory(CThing& owner) -- build the hero inventory component: both bases, the swap/shortcut state, the
// edit-box list, the quick-access / context-sensitive / primitive-handle / opinion vectors and the two menu maps; then size
// the quick-access vectors from the quick-access slot count, the context-sensitive ones from their slot count, and the
// three opinion-expression vectors to six entries
// Leaf: ??0CTCInventory@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00590D32, 473 bytes, `ret 4` (size TU; frame pointer, `leave`).
// Port (agent DEF58, 2026-12-08, PRIORITY def58; Q57-1): onto engine/CTCInventory.h's complete class
//   (FABLE_RETAIL_CTCINVENTORY_ORIGINAL_COMPLETE_CLASS_PASS22, Ego_r.pdb member types on stlport/fable_containers.h / fable_map.h), with the
//   destructor 0x00589C55's opt-ins (NInventory_CTCInventoryBase.h _VTABLE / _LIFETIMES / _ONINITIALACTIVATE) and
//   NHeroInformationScreens_CBase.h's ORIGINAL_MEMBERS_PASS22 class (both PDBs: CBase() user-declared, out of line at 0x0066E734; the
//   landed CTCInventoryStats ctor 0x005CD2A6 form). The row-local model (CEditBoxList / CPODVector / CComponentByLongMap stand-ins) and its
//   `#pragma optimize("y", off)` are gone: the size TU keeps this function's frame by itself (GOTCHAS NF419), and the pragma framed the
//   TU's end-of-file ??_GCTCInventory copy (14 insns, NEQ at 0x00594CD2 once bound: Q57-1). This object's ??_GCTCInventory is now the
//   11-instruction frameless body, symeq-identical to 0x00589C55's (retail's 28 bytes).
// Names: Ego_r.pdb + FableWin.pdb ??0CTCInventory@@QAE@AAVCThing@@@Z (public). Callees (all by their own row's spelling):
//   NInventory::CTCInventoryBase::CTCInventoryBase(CThing&) 0x005BFF07, NHeroInformationScreens::CBase::CBase() 0x0066E734,
//   list<NUISystem::CEditBox*>::list(const allocator&) 0x005931DA (STLport; respelt in this run), map<long,NUISystem::CComponent*>::map()
//   0x00593ED0 (x2; FableWin.pdb; respelt in this run), CTCBase::PeekPlayerManager 0x00686D50 -> CPlayerManager::GetMainPlayer() const
//   0x00449960 -> CPlayer::PlayerInterface (+0x0C) -> CGamePlayerInterface::GetNumberOfQuickAccessItemButtons 0x00445950 /
//   GetNumberOfContextSensitiveItemButtons 0x00445960, vector<long>::resize(n, const long&) 0x004428F0 (x4), the primitive-handle vectors'
//   resize(n) 0x00443F90 (x2), vector<long>::resize(n) 0x004433F0 (ContextSensitiveItems) and vector<CFadeInFadeOutBase>::resize(n)
//   0x00594DF4 (Ego_r + FableWin; respelt in this run). Was the row-local model binding the made-up ??0CEditBoxList@@QAE@ABU?$CAllocator@PAX@@@Z,
//   ??0CComponentByLongMap@@QAE@XZ, ?reserve@?$CPODVector@J@@QAEXK@Z and ?reserve@?$CPODVector@VCFadeInFadeOutBase@@@@QAEXK@Z.
// Out of line, as retail calls them: the container constructors and vector<CEnginePrimitiveHandle>'s destructor are explicit-specialization
//   declarations (retail keeps those bodies at their own addresses, so this TU emits no copy); both resize overloads are declared only
//   (FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY / _ONE_DECL). The members with no initialiser (both CRightHandedSets, the three
//   quick-access flags and timer) are left as retail leaves them; the list's allocator temporary is packed into the dead `owner` slot
//   (`lea eax,[ebp+0Bh]`) and the resize fill value is homed in `owner`'s slot.
// Layout: as the landed destructor 0x00589C55 (Ego_r.pdb CTCInventory, 552 bytes); vftables 0x01250DE4 / 0x01250DD0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_PEEKPLAYERMANAGER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYBASE_LIFETIMES
#define FABLE_RETAIL_CTCINVENTORYBASE_ONINITIALACTIVATE
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#define FABLE_RETAIL_CTCINVENTORY_ORIGINAL_COMPLETE_CLASS_PASS22
#define FABLE_RETAIL_CTCINVENTORY_IMPLICIT_GENERATED_SPECIALS_PASS22
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE_QUICKACCESSBUTTONS
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE_CONTEXTSENSITIVEBUTTONS
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#pragma optimize("s", on)
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInventory.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CFadeInFadeOutBase.h"
#include "engine/CGamePlayerInterface.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
template<> std::list<NUISystem::CEditBox*>::list(const std::allocator<NUISystem::CEditBox*>&);   // 0x005931DA
template<> std::map<long,NUISystem::CComponent*>::map();                                         // 0x00593ED0
template<> std::vector<CEnginePrimitiveHandle>::~vector();                                        // 0x00440C40

CTCInventory::CTCInventory(CThing& owner)
    : NInventory::CTCInventoryBase(owner),
      ThingToAssign(0),
      ThingSlotToSwap(0),
      PComponentSlotToSwap(0),
      ScreenToShortcut(-1),
      OldRotationAngle(0.0f),
      CurrentRotationAngle(0.0f),
      ItemRHSetsApplyTo(0),
      ContextSensitiveUpdate(false),
      AccumFadeTime(0.0f)
{
    long quickAccessSlots = PeekPlayerManager().GetMainPlayer().PlayerInterface->GetNumberOfQuickAccessItemButtons();
    QuickAccessItems.resize(quickAccessSlots, 0);
    QuickAccessUnusableIconPrimitiveHandles.resize(quickAccessSlots);
    QuickAccessPrimitiveHandles.resize(quickAccessSlots * 2);
    long contextSensitiveSlots = PeekPlayerManager().GetMainPlayer().PlayerInterface->GetNumberOfContextSensitiveItemButtons();
    ContextSensitiveItems.resize(contextSensitiveSlots);
    ContextSensitiveFadeTimes.resize(contextSensitiveSlots);
    NumberOfCSOpinionExpressions.resize(6, 0);
    LastCSOpinionExpression.resize(6, 0);
    LastButOneCSOpinionExpression.resize(6, 0);
    PMouse_Pointer = 0;
    PTop_Level_List = 0;
    CurrentOpenMenu = (CURRENT_OPEN_MENU)0;
}
