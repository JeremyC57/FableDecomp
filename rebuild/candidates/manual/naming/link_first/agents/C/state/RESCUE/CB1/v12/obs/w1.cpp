// NUISystem::CFrontEndManager::~CFrontEndManager() -- release frontend screens and owned UI state.
// Retail: 0x005954ad,213 bytes,thiscall.
// Flags: /Os
// Leaf: ??1CFrontEndManager@NUISystem@@UAE@XZ
#define FABLE_RETAIL_CFRONTENDMANAGER_DESTRUCTOR
#define FABLE_RETAIL_COBSERVER_DESTRUCTOR
#define FABLE_RETAIL_CMANAGER_CLEAR
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY   // ~_Rb_tree stays out of line, as retail calls it (0x0052E050, 0x0059B098, 0x00485E45): no size-form copy of 0x0052E050
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
namespace NUISystem { enum EEvent; }
template <> std::set<NUISystem::EEvent>::~set();   // 0x0052E1E0
#include "engine/CFrontEndManager.h"
#include "engine/NUISystem_CManager.h"
NUISystem::CFrontEndManager::~CFrontEndManager()
{
 CloseVirtualKeyboard(false);
 std::map<FRONTEND_SCREEN,CComponent*>::const_iterator iter;
 for(iter=m_mapScreens.begin();iter!=m_mapScreens.end();++iter)
  if(iter->second)delete iter->second;
 CManager::Clear();
 m_pInstance=0;
}