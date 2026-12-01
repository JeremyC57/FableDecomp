// Behaviour test for CDefClassBase::GetPSubDefInfo(const CCharString&) const @ 0x0042DA60 (wfn4 F-WN3A-3): links the row's member and calls it qualified (non-virtual) on a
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
    const CDefClassBase::CSubDefInfo* info = cdef->CDefClassBase::GetPSubDefInfo(*reinterpret_cast<const CCharString*>(storage));
    if (info != 0) { printf("FAIL_0042da60\n"); return 1; }
    printf("PASS_0042da60\n");
    return 0;
}
