// Behaviour test for CDefClassBase::IsParentDef() const @ 0x0042DA70 (wfn4 F-WN3A-3): links the row's member and calls it qualified (non-virtual) on a
// zero-filled object of the header class; the base default ignores the object.
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefClassBase.h"
#include <stdio.h>
#include <string.h>

int main(void)
{
    static unsigned char storage[sizeof(CDefClassBase)];
    memset(storage, 0, sizeof storage);
    CDefClassBase* def = reinterpret_cast<CDefClassBase*>(storage);
    const CDefClassBase* cdef = def;
    if (cdef->CDefClassBase::IsParentDef()) { printf("CDEFCLASSBASE_0042da70_TEST FAIL\n"); return 1; }
    printf("CDEFCLASSBASE_0042da70_TEST PASS\n");
    return 0;
}
