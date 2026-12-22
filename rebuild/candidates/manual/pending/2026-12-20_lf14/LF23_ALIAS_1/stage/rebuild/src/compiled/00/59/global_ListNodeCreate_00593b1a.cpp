// public: struct std::_List_iterator<struct std::pair<class NUISystem::CComponent *, class NUISystem::CComponent *>, struct std::_Nonconst_traits<struct std::pair<class NUISystem::CComponent *, class NU
// Leaf: ?insert@?$list@U?$pair@PAVCComponent@NUISystem@@PAV12@@std@@V?$allocator@U?$pair@PAVCComponent@NUISystem@@PAV12@@std@@@2@@std@@QAE?AU?$_List_iterator@U?$pair@PAVCComponent@NUISystem@@PAV12@@std@@U?$_Nonconst_traits@U?$pair@PAVCComponent@NUISystem@@PAV12@@std@@@2@@2@U32@ABU?$pair@PAVCComponent@NUISystem@@PAV12@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00593B1A; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF23_ALIAS_1; best evidence, one source): the retail caller 0x0058AF10 (CTCInventory::OpenPCOptionsMenu) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?ListNode_Create@@YGPAPAUInsertNode_00593b1a@@PAPAU1@PAU1@K@Z.
// Model: the caller 0x0058AF10's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 1f209eb7c7).
// Link: other callers resolve through the alias table (owner decision 2026-12-21, rows with a third caller spelling):
//   0x00593F1F binds this address as ?InsertBefore@ListWrapper_00593f1f@@QAEXPAKUListIterator_00593f1f@@K@Z
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_CTCINVENTORY_OPTIONSMENU
#define FABLE_RETAIL_CTCINGAMEMENU
#define FABLE_RETAIL_CTCINGAMEMENU_OPENPC
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAKE_PAIR_ARRAYS
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CACTIONPARAMSLONG
#define FABLE_RETAIL_CACTIONPARAMSLONG_INLINE_DTOR_PASS27    
#define FABLE_RETAIL_CACTIONPARAMULONG
#define FABLE_RETAIL_CACTIONPARAMULONG_INLINE_DTOR    
#define FABLE_RETAIL_CACTIONPARAMEBOOL
#define FABLE_RETAIL_CACTIONPARAMEBOOL_INLINE_DTOR    
#define FABLE_RETAIL_CREDEFINERLIST_SETACCEPTBUTTON
#define FABLE_RETAIL_CUSERPROFILEMANAGER_DISPLAYMODES
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_ANTIALIASING
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#include "stlport/fable_containers.h"
#include "engine/CDisplayManager.h"
#include "engine/CUserProfileManager.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCInventory.h"
#include "engine/CTCInGameMenu.h"
#include "engine/CSystemManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CComponent.h"
#include "engine/NUISystem_CViewport.h"
#include "engine/NUISystem_CText.h"
#include "engine/NUISystem_CSlider.h"
#include "engine/NUISystem_CTextSlider.h"
#include "engine/NUISystem_CRedefinerList.h"
#include "engine/NUISystem_CUIState.h"
#include "engine/NUISystem_CAction.h"
#include "engine/NUISystem_CActionParamSLONG.h"
#include "engine/NUISystem_CActionParamULONG.h"
#include "engine/NUISystem_CActionParamEBOOL.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_map.h"
using NUISystem::CComponent;
using NUISystem::CViewport;
using NUISystem::CText;
using NUISystem::CSlider;
using NUISystem::CTextSlider;
using NUISystem::CRedefinerList;
using NUISystem::CUIState;
using NUISystem::CAction;
using NUISystem::CActionParamSLONG;
using NUISystem::CActionParamULONG;
using NUISystem::CActionParamEBOOL;
CWideString __fastcall GFIntToWideString(long value);
typedef std::map<unsigned long, CUIState, std::less<unsigned long>, std::allocator<std::pair<const unsigned long, CUIState> > > CUIStateMap;

#pragma optimize("s", on)
template std::_List_iterator<std::pair<NUISystem::CComponent *, NUISystem::CComponent *>, std::_Nonconst_traits<std::pair<NUISystem::CComponent *, NUISystem::CComponent *> > > std::list<std::pair<NUISystem::CComponent *, NUISystem::CComponent *>, std::allocator<std::pair<NUISystem::CComponent *, NUISystem::CComponent *> > >::insert(std::_List_iterator<std::pair<NUISystem::CComponent *, NUISystem::CComponent *>, std::_Nonconst_traits<std::pair<NUISystem::CComponent *, NUISystem::CComponent *> > >, std::pair<NUISystem::CComponent *, NUISystem::CComponent *> const &);
