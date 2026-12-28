// NUISystem::CFrontEndManager::~CFrontEndManager() -- release frontend screens and owned UI state.
// Retail: 0x005954ad,213 bytes,thiscall.
// Flags: /Os
// Leaf: ??1CFrontEndManager@NUISystem@@UAE@XZ
#define FABLE_RETAIL_CFRONTENDMANAGER_DESTRUCTOR
#define FABLE_RETAIL_COBSERVER_DESTRUCTOR
#define FABLE_RETAIL_CMANAGER_CLEAR
#define FABLE_RETAIL_SPEECH_SET_DTOR26          // std::set declares its destructor, as its home 0x0052E1E0 has it
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY   // ~_Rb_tree stays out of line, as retail calls it (0x0052E050, 0x0059B098, 0x00485E45): no size-form copy of 0x0052E050
#ifdef _MSC_VER
#pragma optimize("t", on)       // the headers for speed: CObserver::`scalar deleting destructor' 0x0052E2F0 is SPEED code in Fable.exe
#endif
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/NUISystem_enums.h"
#include "stlport/fable_vector_ccharstring_dtor.h"   // ~vector<CCharString> 0x00414EA0 is SPEED code: called, no copy here
namespace std { template<> set<NUISystem::EEvent>::~set(); }   // 0x0052E1E0, called by the CObserver destructor
#include "engine/CFrontEndManager.h"
#include "engine/NUISystem_CManager.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
NUISystem::CFrontEndManager::~CFrontEndManager()
{
 CloseVirtualKeyboard(false);
 std::map<FRONTEND_SCREEN,CComponent*>::const_iterator iter;
 for(iter=m_mapScreens.begin();iter!=m_mapScreens.end();++iter)
  if(iter->second)delete iter->second;
 CManager::Clear();
 m_pInstance=0;
}