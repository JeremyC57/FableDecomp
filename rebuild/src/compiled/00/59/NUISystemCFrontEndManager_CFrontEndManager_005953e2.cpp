// NUISystem::CFrontEndManager::CFrontEndManager() -- construct the front-end manager: observer base, containers, and cleared screen / profile /
//   installation state.
// Leaf: ??0CFrontEndManager@NUISystem@@QAE@XZ
// Retail: Fable.exe @ 0x005953E2, 203 bytes, returns this.
// Body: CObserver() base (0x0052D9E0, 0x14 bytes); vptr 0x012521A8 (RTTI CFrontEndManager : CObserver); member ctors in declaration order:
//   MediaPlayerErrorString (CWideString() 0x0099AED0), UIActionParams (the _List_base ctor 0x0042AB01 of its std::list, with a default allocator
//   temporary), m_stackScreens (stack ctor 0x0059B310), m_vComponents (inline zero), m_mapScreens (map ctor 0x0059B32A), m_pVirtualKeyboard = 0,
//   m_bStartNewGame = false, the four file vectors (inline zero), the screen pointers and GoToKeyboard cleared, GameToLoad / ProfileToDelete
//   (CWideString()), m_bQuitFromGame = false, Signatures (map ctor 0x00486055), InstallationPaused = FinalInstallationNeverPause = false. PGameComponent,
//   the three block / save counts and InstallationPauseStartTime are left uninitialised, as retail.
// Layout: Ego_r.pdb CFrontEndManager member order with STLport sizes (list 4, deque 0x28, vector 0xc, map 0xc): the matched rows' m_stackScreens +0x20,
//   m_bStartNewGame +0x64, PScreenToDeactivate +0x98, GoToKeyboard +0xa0, Signatures +0xc4.
// Opt: size TU (unaligned entry); the two upper vectors are zeroed through `lea eax` by the size optimiser. Shape: the vector ctor is STLport's
//   (allocator argument, _M_end_of_storage an _STLP_alloc_proxy built by its own ctor): with a plain three-member init list the next lea for m_mapScreens
//   is scheduled one store earlier.
// Pick-any: ??0?$list@PAVCActionParam@NUISystem@@V?$allocator@PAVCActionParam@NUISystem@@@std@@@std@@QAE@ABV?$allocator@PAVCActionParam@NUISystem@@@1@@Z
//   (unreferenced: its call of the base constructor is expanded here, as in retail) equals the copy of the landed 0x0041E3F6.
#define FABLE_RETAIL_STLP_DEQUE_COPY_CTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CFRONTENDMANAGER_DESTRUCTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_FLASH_MAP_CTOR_DECL_PASS30
#define FABLE_RETAIL_STLP_DEQUE_ALLOCATOR_CTOR
#define FABLE_RETAIL_STLP_DEQUE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CFrontEndManager.h"
#pragma optimize("s", on)
namespace NUISystem {
CFrontEndManager::CFrontEndManager()
    : m_pVirtualKeyboard(0), m_bStartNewGame(false), PScreenToDeactivate(0), PScreenToActivate(0), GoToKeyboard(false),
      PScreenToDeactivateForStartGame(0), PScreenToDeactivateForLoadGame(0), m_bQuitFromGame(false),
      InstallationPaused(false), FinalInstallationNeverPause(false)
{
}
}
