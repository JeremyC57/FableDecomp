// std::map<FRONTEND_SCREEN, NUISystem::CComponent*>::map() -- STLport 4.6 map default constructor: the tree constructor with empty less / allocator temporaries
// Leaf: ??0?$map@W4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@U?$less@W4FRONTEND_SCREEN@@@std@@V?$allocator@U?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@std@@@5@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0059B32A, 25 bytes, compiled for size; its one call is at 0x0059541D in 0x005953E2 (NUISystem::CFrontEndManager::m_mapScreens).
// Name: FableWin.pdb and Ego_d.pdb. Callee: the tree constructor 0x0059B06E.
#define FABLE_RETAIL_STLP_MAP
#include "engine/FRONTEND_SCREEN.h"
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; }
#pragma optimize("s", on)
template std::map<FRONTEND_SCREEN, NUISystem::CComponent*, std::less<FRONTEND_SCREEN>, std::allocator<std::pair<const FRONTEND_SCREEN, NUISystem::CComponent*> > >::map();
