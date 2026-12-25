// Leaf: ??0CFrontEndManager@NUISystem@@QAE@XZ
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
