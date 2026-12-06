// Behaviour test for 0x007EA290 CTCTargeted::IsZTargetable: driven through a raw buffer laid out as the Ego_r members (TargetingFlags +0x0C,
// Targetable +0x10); the polymorphic class is never constructed.
#include <cstdio>
#include <cstring>
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCTARGETED
#define FABLE_RETAIL_CTCTARGETED_ISZTARGETABLE_DECL
#include "engine/CTCTargeted.h"

static unsigned char buf[0x18];
static bool run(unsigned int flags, unsigned char targetable)
{
    memset(buf, 0xEE, sizeof(buf));
    memcpy(buf + 0x0C, &flags, 4);
    buf[0x10] = targetable;
    return reinterpret_cast<const CTCTargeted*>(buf)->IsZTargetable();
}

int main()
{
    bool ok = true;
    ok &= (run(0, 1) == false);            // no flags
    ok &= (run(0x20, 0) == false);         // not targetable
    ok &= (run(0x01, 1) == false);         // Z bit clear
    ok &= (run(0x20, 1) == true);
    ok &= (run(0x21, 5) == true);
    ok &= (run(0xFFFFFFDF, 1) == false);
    ok &= (run(0x120, 1) == true);
    if (ok) printf("007ea290_TEST PASS\n");
    else    printf("007ea290_TEST FAIL\n");
    return 0;
}
