// NUISystem::CObserver::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class
// Leaf: ??_GCObserver@NUISystem@@UAEPAXI@Z
#define FABLE_RETAIL_COBSERVER_DESTRUCTOR
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#include "engine/NUISystem_CComponent.h"
namespace {
void EmitCObserverDeletingDestructor(NUISystem::CObserver* p)
{
    p->NUISystem::CObserver::~CObserver();
}
}
