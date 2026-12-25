// CNavigatorManager::AddNewClassType(const CClassTypeInit&) -- hands the class type on to the class factory
// Leaf: ?AddNewClassType@CNavigatorManager@@UAEXABVCClassTypeInit@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A17590, slot 1 of the class table 0x0129CA84 and of no other table; `jmp 0x00A36F90`, CClassFactory::AddNewClassType.
#define FABLE_RETAIL_VT_CNAVIGATORMANAGER
#include "engine/CNavigatorManager.h"

void CNavigatorManager::AddNewClassType(const CClassTypeInit& init)
{
    CClassFactory::AddNewClassType(init);
}
