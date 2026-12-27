// Behaviour test for 0x005D9BF0 CTCInventoryItem::OnSerialise(CPersistContext&, bool). It links the row's own object.
// From the code in Fable.exe: a saving context (mode 1 or 3) gets the UID at +0x18 of the thing that owns the inventory at +0x10, or 0 without an inventory; any other mode reads into +0x18 of the item. The default is 0.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_PDEF
#define FABLE_RETAIL_VT_CTCINVENTORYITEM
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCInventoryItem.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CPersistContext.h"
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned char g_object[0x400], g_blob[0x400], g_thing[0x100]; static char g_log[2048];
template<class T> static T& At(void* p, int offset) { return *(T*)((char*)p + offset); }
static bool Only(int from, int to) { for (int i = 0; i < (int)sizeof g_object; ++i) if ((i < from || i >= to) && g_object[i] != 0xAB) return false; return true; }    // nothing else in the object changed
static void Log(const char* what, const void* where)            // what ran, and for which offset of the object
{
    unsigned offset = (unsigned)((const char*)where - (const char*)g_object);
    if (offset < 0x400) sprintf(g_log + strlen(g_log), "%s%x ", what, offset); else sprintf(g_log + strlen(g_log), "%slocal ", what);
}
static unsigned __int64 g_seen, g_give;
template<> void CPersistContext::Transfer<unsigned __int64>(const char* name, unsigned __int64& value, const unsigned __int64& initial)
{
    CHECK((void*)this == (void*)g_blob && initial == 0); strcat(g_log, name); Log("+", &value); g_seen = value; value = g_give;
}
int main()
{
    memset(g_object, 0xAB, sizeof g_object);
    CTCInventoryItem* item = (CTCInventoryItem*)g_object; static unsigned char inventory[0x20]; static const long modes[5] = { 0, 1, 2, 3, 4 };
    At<void*>(inventory, 4) = g_thing; At<unsigned __int64>(g_thing, 0x18) = 0x123456789ABCDEF0; g_give = 0x1122334455667788;
    for (int i = 0; i < 5; ++i) for (int with = 0; with < 2; ++with) {
        memset(g_object, 0xAB, sizeof g_object); At<void*>(g_object, 0x10) = with ? inventory : 0; At<unsigned __int64>(g_object, 0x18) = 0x55; g_log[0] = 0; At<long>(g_blob, 0x18) = modes[i];
        item->CTCInventoryItem::OnSerialise(*(CPersistContext*)g_blob, true);
        if (modes[i] == 1 || modes[i] == 3) CHECK(strcmp(g_log, "InventoryUID+local ") == 0 && g_seen == (with ? 0x123456789ABCDEF0 : 0) && At<unsigned __int64>(g_object, 0x18) == 0x55);
        else CHECK(strcmp(g_log, "InventoryUID+18 ") == 0 && g_seen == 0x55 && At<unsigned __int64>(g_object, 0x18) == 0x1122334455667788);
        CHECK(Only(0x10, 0x20));
    }
    if (g_fails) { printf("log %s\n", g_log); return 1; }
    printf("005d9bf0_TEST PASS\n");
    return 0;
}
