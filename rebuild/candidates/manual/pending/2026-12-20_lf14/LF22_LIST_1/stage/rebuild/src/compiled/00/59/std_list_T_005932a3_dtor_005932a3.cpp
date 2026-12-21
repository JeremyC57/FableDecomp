// std::_List_base<pair<NUISystem::CComponent*, NUISystem::CComponent*> >::~_List_base() -- STLport 4.6 (stlport/fable_containers.h), explicit instantiation
// Leaf: ??1?$_List_base@U?$pair@PAVCComponent@NUISystem@@PAV12@@std@@V?$allocator@U?$pair@PAVCComponent@NUISystem@@PAV12@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005932A3, 71 bytes; RELOCATION_MATCH at HEAD of this kit.
// Identity (LF22, LF22_LIST_1; best evidence, one source): the retail caller(s) 0x0058AF10 (CTCInventory::OpenPCOptionsMenu) bind this
//   address under exactly this spelling (census); no PDB name set lists STL instances, so the instance types are the callers'
//   (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ??1list_T_005932a3@std@@QAE@XZ.
//   The body is the shared header's STLport member; the explicit instantiation emits it as its own COMDAT.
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
#define FABLE_RETAIL_CACTIONPARAMSLONG_INLINE_DTOR_PASS27   // DEF53: the class's inline dtor (both PDBs: user-declared public virtual); this TU's ??_G copy expands it
#define FABLE_RETAIL_CACTIONPARAMULONG
#define FABLE_RETAIL_CACTIONPARAMULONG_INLINE_DTOR   // DEF53: the class's inline dtor (both PDBs: user-declared public virtual); this TU's ??_G copy expands it
#define FABLE_RETAIL_CACTIONPARAMEBOOL
#define FABLE_RETAIL_CACTIONPARAMEBOOL_INLINE_DTOR   // DEF51: the inline ~CActionParamEBOOL; this /Os TU's ??_GCActionParamEBOOL copy is retail's 0x0047CEF3 body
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
#pragma optimize("s", on)

template std::_List_base<std::pair<NUISystem::CComponent*, NUISystem::CComponent*>, std::allocator<std::pair<NUISystem::CComponent*, NUISystem::CComponent*> > >::~_List_base<std::pair<NUISystem::CComponent*, NUISystem::CComponent*>, std::allocator<std::pair<NUISystem::CComponent*, NUISystem::CComponent*> > >(void);
