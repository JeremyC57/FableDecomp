#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
#pragma inline_depth(0)
#include "engine/CCountedPointer.h"
#pragma inline_depth()
#pragma optimize("s", off)
#pragma optimize("t", on)
namespace NUISystem { class CAction; }
template void std::_List_base<CCountedPointer<NUISystem::CAction>, std::allocator<CCountedPointer<NUISystem::CAction> > >::clear();
