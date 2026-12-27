// Free-function forwarder VC7.1 tail-calls (`jmp rel32`): same signature, no cleanup.
// Leaf: ?AddNewClassType@CNavigatorManager@@UAEXABVCClassTypeInit@@@Z
#define FABLE_RETAIL_VT_CNAVIGATORMANAGER
#include "engine/CNavigatorManager.h"

void CNavigatorManager::AddNewClassType(const CClassTypeInit& init)
{
    CClassFactory::AddNewClassType(init);
}
