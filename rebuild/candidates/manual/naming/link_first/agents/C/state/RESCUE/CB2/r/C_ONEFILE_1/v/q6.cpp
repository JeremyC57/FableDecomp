#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
namespace NUISystem { class CAction; }
template void std::_List_base<CCountedPointer<NUISystem::CAction>, std::allocator<CCountedPointer<NUISystem::CAction> > >::clear();
