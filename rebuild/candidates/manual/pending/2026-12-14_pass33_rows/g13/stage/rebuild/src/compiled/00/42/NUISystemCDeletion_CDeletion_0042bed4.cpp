// NUISystem::CDeletion::CDeletion() -- default-constructs a UI component deletion record: Method left unset, empty AssociatedParents list
// Leaf: ??0CDeletion@NUISystem@@QAE@XZ
// Retail: Fable.exe @ 0x0042BED4, 22 bytes, returns this: constructs the list at +4 through _List_base<CComponent*>::_List_base(const allocator&)
//   0x0042ABAF (list's own inline constructor expanded) with a default allocator temporary (`lea eax,[esp+7]`). Catalog label CBankFile::GetBankHandle is wrong.
// Identity (sweep2): was landed as NUISystem::CAction::CAction, but (a) the object is 8 bytes and goes BY VALUE to
//   CComponent::SetDeletion(CDeletion) (NUISystem::CManager 0x0041E922: ctor into [ebp-0x248], `mov [ebp-0x248],1`, copy via
//   CDeletion's copy ctor 0x0042CD84, `call [edi+0xf8]` = vtable slot 62 SetDeletion), and its partner dtor 0x0042BEEA
//   destroys the +4 list with ~list<NUISystem::CComponent*> 0x0042ABCA; (b) Ego_r.pdb CDeletion is {EDeletionMethod Method;
//   list<CComponent*> AssociatedParents} (one list), while CAction holds two lists and a bool (16 bytes in retail).
//   Name set: ??0CDeletion@NUISystem@@QAE@XZ.
// Port (NF241, 2026-11-22, the list<CComponent*> family pass): the row-local std::allocator / std::list / CDeletion models are
//   replaced by the shared stlport/fable_containers.h and engine/NUISystem_CDeletion.h (FABLE_RETAIL_CDELETION: the user-declared
//   out-of-line constructors). The call binds 0x0042ABAF as _List_base<CComponent*>'s constructor (was ??0?$list@..): retail
//   0x0042B6A6 is list<CComponent*>'s own size-optimised list(const allocator&) COMDAT, `push [esp+8] ; mov esi,ecx ; call
//   0x0042ABAF` (STLport 4.6 _list.h: the sentinel allocation lives in _List_base); FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE declares
//   that constructor out of line, as this TU calls it.
// Flags: /O2 /Oy /W3
// Coordinator fix (pass 33 rows kit g13, route R-LNK2005-HEADER, 2026-12-14): retail emitted ??0CDeletion@NUISystem@@QAE@XZ
//   once per user as a pick-any COMDAT; this row defined it strongly, so Codex pass 33 row 0x00590F0B, which emits the same
//   shared-header body, gave LNK2005 in the real link. The row now takes that row's header text (its whole prelude below, comments
//   dropped) and emits the one pick-any COMDAT through an anonymous-namespace helper (GOTCHAS nf86 / nf88; the g05 form).
//   Was: a row-local model and strong definition (7 lines).
#define FABLE_RETAIL_CTHING_COMPONENT_QUERY_PASS27
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_CACTIONPARAMSLONG_INLINE_DTOR_PASS27
#define FABLE_RETAIL_CACTIONPARAMULONG_INLINE_DTOR
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27
#include "fable_compiler.h"
#include "rebuild_abi.h"
#define FABLE_RETAIL_CTCINVENTORY_ITEMCATEGORYLIST
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CTCINVENTORY_ITEMENTRY
#define FABLE_RETAIL_CCLICKABLE_SHARED_ACTION
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGOBJECTDEF_SIZE_BODY
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CDEFPOINTER_ORIGINAL_DIRECT_DEREF_PASS26
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CABILITYDEF_SUBDEF
#define FABLE_RETAIL_CABILITYDEF_STATGETTYPENAME
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_BUILDINGTHING
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_CTCINVENTORY_QUICKACCESS
#define FABLE_RETAIL_CTCINVENTORY_PCMENUS
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_CATEGORY
#define FABLE_RETAIL_CTCINVENTORYITEM_CARDDEFS
#define FABLE_RETAIL_CTCINVENTORYITEM_KINDS
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR_ERASE_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CACTIONPARAMSLONG
#define FABLE_RETAIL_CACTIONPARAMULONG
#define FABLE_RETAIL_INVENTORY_EXPRESSIONS_PASS26
#ifdef _MSC_VER
#pragma optimize("t",on)
#pragma optimize("y",on)
#endif
#include "stlport/fable_containers.h"
#ifdef _MSC_VER
#pragma optimize("t",on)
#pragma optimize("y",on)
#endif
namespace std {
template<> inline pair<long,long>* FABLE_FASTCALL __uninitialized_fill_n<pair<long,long>*,unsigned int,pair<long,long> >(pair<long,long>* first,unsigned int n,const pair<long,long>& x,const __false_type&) {
    pair<long,long>* cur=first;
    for(;n>0;--n,++cur) _Construct(&*cur,x);
    return cur;
}
}
#ifdef _MSC_VER
#pragma optimize("s",on)
#pragma optimize("y",on)
#endif
#include "engine/NUISystem_CComponent.h"
#include "engine/NUISystem_CActionParamSLONG.h"
#include "engine/NUISystem_CActionParamULONG.h"
#ifdef _MSC_VER
#pragma optimize("t",on)
#pragma optimize("y",on)
#endif
#include "engine/GFDebugPDynamicCast.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInventory.h"
#include "engine/CThingObjectDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCInventoryItem.h"
#include "engine/CMainGameComponent.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CList.h"
#include "engine/NUISystem_CSprite.h"
#include "engine/NUISystem_CAction.h"
#include "engine/NUISystem_CActionParamSLONG.h"
#include "engine/NUISystem_CActionParamULONG.h"
#include "engine/fable_script_text.h"
#include "engine/CCountedPointer.h"
#include "engine/_quarantine/CAbilityDef.h"

using NUISystem::CComponent;
using NUISystem::CList;
using NUISystem::CSprite;
using NUISystem::CAction;
using NUISystem::CActionParamSLONG;
using NUISystem::CActionParamULONG;


#include "engine/CThing.h"
#include "engine/CTCTargetingBase.h"
#include "engine/ThingAlive.h"
#include "engine/NUISystem_CText.h"
#include "engine/NUISystem_CViewport.h"
#include "engine/NUISystem_CDeletion.h"
#include "engine/CTCInventoryStats.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif

#include <new>                                         // placement new (the scaffolding use below)
namespace {
// Fidelity: scaffolding, not retail: makes this object emit the shared body out of line as a pick-any COMDAT (retail
// 0x0042BED4 is that out-of-line copy). Internal to this TU; never called. The class's default constructor is implicit in this
// configuration (the held row's), so the compiler defines it at its first use: DefineOwnerConstructor uses it first at the command-line
// inline depth (the body expands the list constructor, as retail's does), and EmitOwnerConstructor, at depth 0, calls that definition
// out of line, which emits the COMDAT.
void DefineOwnerConstructor(void* where) { new (where) NUISystem::CDeletion(); }
#pragma inline_depth(0)
void EmitOwnerConstructor(void* where) { new (where) NUISystem::CDeletion(); }
#pragma inline_depth()
}
