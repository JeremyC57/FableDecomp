// Leaf: ??0?$map@W4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@U?$less@W4FRONTEND_SCREEN@@@std@@V?$allocator@U?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@std@@@5@@std@@QAE@XZ
#define FABLE_RETAIL_STLP_MAP
#include "engine/FRONTEND_SCREEN.h"
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; }
#pragma optimize("s", on)
template std::map<FRONTEND_SCREEN, NUISystem::CComponent*, std::less<FRONTEND_SCREEN>, std::allocator<std::pair<const FRONTEND_SCREEN, NUISystem::CComponent*> > >::map();
