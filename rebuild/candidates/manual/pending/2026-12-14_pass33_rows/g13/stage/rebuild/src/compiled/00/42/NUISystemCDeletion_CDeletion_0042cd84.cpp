// NUISystem::CDeletion::CDeletion(const CDeletion& other) -- copy constructor of the UI component deletion record: Method copied inline, AssociatedParents through the list copy constructor
// Leaf: ??0CDeletion@NUISystem@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0042CD84, 29 bytes, `ret 4`:
//   mov eax,[esp+4] ; push esi ; mov esi,ecx ; mov ecx,[eax] ; add eax,4 ; mov [esi],ecx ; push eax ; lea ecx,[esi+4] ;
//   call list<CComponent*>::list(const list&) 0x0042BF06 ; mov eax,esi ; pop esi ; ret 4
// Identity (sweep2, FINDINGS chunk 474 "0x42CD84 = CDeletion copy ctor"): the name sets hold ??0CDeletion@NUISystem@@QAE@ABV01@@Z;
//   Ego_r.pdb NUISystem::CDeletion is {EDeletionMethod Method +0; list<NUISystem::CComponent*> AssociatedParents +4} (8 bytes in
//   retail, the STLport list is one node pointer). Its 88 callers (NUISystem::CManager 0x0041E6D3, ...) copy a local built by
//   CDeletion::CDeletion() 0x0042BED4 into the by-value argument of CComponent::SetDeletion(CDeletion) (vtable slot 62,
//   `call [edi+0xf8]`). Was the generated stand-in SPairLongCSecond_0042bf06 (catalog "pair<unsigned long,CAnimationEntry>").
// Flags: /O2 /Oy /W3
// Coordinator fix (pass 33 rows kit g13, route R-LNK2005-HEADER, 2026-12-14): retail emitted ??0CDeletion@NUISystem@@QAE@ABV01@@Z
//   once per user as a pick-any COMDAT; this row defined it strongly, so Codex pass 33 row 0x00590F0B, which emits the same
//   shared-header body, gave LNK2005 in the real link. The row now takes that row's header text (its whole prelude below, comments
//   dropped) and emits the one pick-any COMDAT through an anonymous-namespace helper (GOTCHAS nf86 / nf88; the g05 form).
//   Was: a row-local model and strong definition (26 lines).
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
// 0x0042CD84 is that out-of-line copy). Internal to this TU; never called.
#pragma inline_depth(0)
void EmitOwnerConstructor(void* where, const NUISystem::CDeletion& other) { new (where) NUISystem::CDeletion(other); }
#pragma inline_depth()
}
