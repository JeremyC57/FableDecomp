#include <stdio.h>
#define FABLE_RETAIL_CINITBASECLASS_UNINITIALISE
#define FABLE_RETAIL_CINITBASECLASS_VALIDATE
#include "engine/CInitBaseClass.h"

unsigned long GNoInitClassesInitialised;
static bool constructValid;
CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
CInitBaseClass::CInitBaseClass() : Valid(constructValid) {}
void CInitBaseClass::Validate() const {}

#ifndef FABLE_TEST_LINK_SUBJECT
inline void CInitBaseClass::Uninitialise()
{
    if (Valid == true) {
        --GNoInitClassesInitialised;
        Valid = false;
    }
}
CInitBaseClass::~CInitBaseClass()
{
    Uninitialise();
}
#endif

int main()
{
    GNoInitClassesInitialised = 7;
    constructValid = false;
    { CInitBaseClass object; }
    if (GNoInitClassesInitialised != 7)
        return 1;
    constructValid = true;
    { CInitBaseClass object; }
    if (GNoInitClassesInitialised != 6)
        return 1;
    puts("0099a410_TEST PASS");
    return 0;
}
