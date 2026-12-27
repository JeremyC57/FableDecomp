// Behaviour test for 00c1e750: CDriverGroup::GetOtherDriverCount -- returns the number of drivers in the second list and changes nothing
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CDRIVERGROUP_COUNTS
#include "libpk/CDriverGroup.h"

int main()
{
    union { unsigned long align; unsigned char bytes[sizeof(CDriverGroup)]; } storage, before;
    memset(&storage, 0, sizeof(storage));
    CDriverGroup* group = reinterpret_cast<CDriverGroup*>(storage.bytes);   // no constructor: it would want a bank
    group->m_loopingDrivers.m_count = 3;
    group->m_loopingDrivers.m_capacity = 4;
    group->m_otherDrivers.m_capacity = 9;
    group->m_otherDrivers.m_count = 7;
    memcpy(&before, &storage, sizeof(before));
    if (group->GetOtherDriverCount() != 7) { printf("FAIL count\n"); return 1; }
    group->m_otherDrivers.m_count = 0;
    if (group->GetOtherDriverCount() != 0) { printf("FAIL empty\n"); return 1; }
    group->m_otherDrivers.m_count = 7;
    if (memcmp(&before, &storage, sizeof(before))) { printf("FAIL changed\n"); return 1; }
    printf("OK_00c1e750");
    return 0;
}
