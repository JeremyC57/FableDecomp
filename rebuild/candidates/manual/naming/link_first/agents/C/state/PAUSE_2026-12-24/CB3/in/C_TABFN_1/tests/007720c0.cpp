// Behaviour test for 0x007720C0: links the row object and calls CTCShop::OnCreate(). ShopKeeperAvailable (+0x24, private) is cleared; no other byte of the object changes.
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCSHOP_VALIDSTOCK
#include "fable_string.h"
#include "engine/CTCShop.h"

static char g_storage[sizeof(CTCShop)];
int main(void)
{
    unsigned i;
    memset(g_storage, 1, sizeof g_storage);
    ((CTCShop*)g_storage)->CTCShop::OnCreate();
    for (i = 0; i < sizeof g_storage; ++i)
        if (g_storage[i] != (i == 0x24 ? 0 : 1)) { printf("007720c0_TEST FAIL at +0x%x\n", i); return 1; }
    printf("PASS_007720c0\n");
    return 0;
}
