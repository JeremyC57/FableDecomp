#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#include <new>
#include "stlport/fable_map.h"
#pragma optimize("s", on)

namespace NUISystem {
class CComponent {
public:
    virtual ~CComponent();                           // slot 0: the scalar deleting destructor
};
}

enum FRONTEND_SCREEN { FRONTEND_SCREEN_NONE };



namespace NUISystem {
class CFrontEndManager {
public:
    unsigned char                                   _pad00[0x20];     // vtable, MediaPlayerErrorString, ...
    std::stack<CComponent*>                         m_stackScreens;   // +0x20
    std::vector<CComponent*>                        m_vComponents;    // +0x48
    std::map<FRONTEND_SCREEN, CComponent*>          m_mapScreens;     // +0x54
    void ClearComponents();
};

void CFrontEndManager::ClearComponents()
{
    while (!m_stackScreens.empty())
        m_stackScreens.pop();
    for (std::map<FRONTEND_SCREEN, CComponent*>::iterator it = m_mapScreens.begin(); it != m_mapScreens.end(); ++it)
        delete it->second;
    m_mapScreens.clear();
}
}