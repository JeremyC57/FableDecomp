// Leaf: ?Uninitialise@CInitBaseClass@@IAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CINITBASECLASS_UNINITIALISE
#include "engine/CInitBaseClass.h"

extern unsigned long GNoInitClassesInitialised;                                      // 0x013BCA14

void CInitBaseClass::Uninitialise()
{
    if (Valid == true) {
        --GNoInitClassesInitialised;
        Valid = false;
    }
}
