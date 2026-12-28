#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
namespace NUISystem { class CAction; }

void DeleteActionList(std::list<CCountedPointer<NUISystem::CAction> >* list)   // a `delete` site makes the compiler write the function
{
    delete list;
}
