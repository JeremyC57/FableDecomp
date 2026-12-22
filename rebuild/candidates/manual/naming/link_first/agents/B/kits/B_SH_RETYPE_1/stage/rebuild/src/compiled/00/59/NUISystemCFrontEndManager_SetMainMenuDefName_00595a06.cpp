// NUISystem::CFrontEndManager::SetMainMenuDefName(const CCharString&) -- replace the main-menu screen component when its definition name changes, creating and activating it if absent
// Leaf: ?SetMainMenuDefName@CFrontEndManager@NUISystem@@IAEXABVCCharString@@@Z
// Retail: Fable.exe @ 0x00595A06, 211 bytes, `ret 4`.
// Body: if m_mapScreens[0] (map::operator[] 0x0059B5D7): if m_mapScreens[0]->GetDefName() (slot 84, CCharString by value)
// != name (CCharString::operator!= 0x0099E900; temporary destroyed by ~CCharString 0x0099EAE0): delete m_mapScreens[0]
// (virtual scalar-deleting dtor slot 0, flag 1) and set it to 0. Then if m_mapScreens[0] is null:
// m_mapScreens[0] = CManager::GetInstance() (0x0041E5F2)->CreateComponent(name, false) (0x0041DB1D);
// m_mapScreens[0]->Activate() (slot 43, +0xac).
// Layout: m_mapScreens +0x54 (as the matched 0x00597B20 / 0x0059686D). Slot names 43/84 not recovered from the PDB;
// slot 84 is a 0-arg method returning CCharString by value (hidden return pointer), slot 43 a 0-arg void.
// Opt: size TU (unaligned entry) with a frame pointer.
// Model: the shared headers; CComponent slot 43 is Initialise, slot 84 GetName (engine/NUISystem_CComponent.h); define set of the landed 0x00596763.
#pragma optimize("s", on)
#pragma optimize("y", off)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CFRONTENDMANAGER_DESTRUCTOR
#define FABLE_RETAIL_CFRONTENDMANAGER_SETMAINMENUDEFNAME
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "stlport/fable_deque.h"
#include "fable_string.h"
#include "engine/CFrontEndManager.h"
#include "engine/NUISystem_CManager.h"

namespace NUISystem {
void CFrontEndManager::SetMainMenuDefName(const CCharString& name)
{
    if (m_mapScreens[FRONTEND_SCREEN_MAIN_MENU])
    {
        if (m_mapScreens[FRONTEND_SCREEN_MAIN_MENU]->GetName() != name)
        {
            delete m_mapScreens[FRONTEND_SCREEN_MAIN_MENU];
            m_mapScreens[FRONTEND_SCREEN_MAIN_MENU] = 0;
        }
    }
    if (!m_mapScreens[FRONTEND_SCREEN_MAIN_MENU])
    {
        m_mapScreens[FRONTEND_SCREEN_MAIN_MENU] = CManager::GetInstance()->CreateComponent(name, false);
        m_mapScreens[FRONTEND_SCREEN_MAIN_MENU]->Initialise();
    }
}
}
