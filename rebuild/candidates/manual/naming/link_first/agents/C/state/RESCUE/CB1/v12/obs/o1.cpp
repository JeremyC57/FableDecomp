#define FABLE_RETAIL_COBSERVER_DESTRUCTOR
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
void __cdecl operator delete(void* block);         // 0x00BFE9BC
namespace NUISystem { enum EEvent; }
template <> std::set<NUISystem::EEvent>::~set();       // 0x0052E1E0
#include "engine/NUISystem_CComponent.h"
NUISystem::CObserver::CObserver()
    : PreventObservation(false)
{
}
