// Behaviour test for CDefClassBase::GetInstantiationName() const @ 0x0042DA10 (wfn4 F-WN3A-3): links the row's member and calls it qualified (non-virtual) on a
// zero-filled object of the header class; the base default ignores the object.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CDefClassBase.h"
#include <stdio.h>
#include <string.h>

int main(void)
{
    static unsigned char storage[sizeof(CDefClassBase)];
    memset(storage, 0, sizeof storage);
    CDefClassBase* def = reinterpret_cast<CDefClassBase*>(storage);
    const CDefClassBase* cdef = def;
    CDefString name = cdef->CDefClassBase::GetInstantiationName();
    long table_pos;
    memcpy(&table_pos, &name, sizeof table_pos);
    if (sizeof(CDefString) != 4 || table_pos != -1) { printf("FAIL_0042da10 table_pos=%ld\n", table_pos); return 1; }
    printf("OK_0x0042da10\n");
    return 0;
}
