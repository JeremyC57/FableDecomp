// Behaviour test for 0x00619F30 CTCInventoryMap::OnItemSelected(long, bool&). It links the row's own object.
// The function writes false to its second argument, whatever the item is, and leaves the object alone.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCINVENTORYMAP_LOGBOOK
#define FABLE_RETAIL_CTCINVENTORYMAP_MAPMEMBERS
#define FABLE_RETAIL_VT_CTCINVENTORYMAP
class CThing;
#include "engine/CRegion.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CTCInventoryMap.h"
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
int main()
{
    memset(g_object, 0xAB, sizeof g_object);
    CTCInventoryMap* inventory = (CTCInventoryMap*)g_object; bool result[3] = { true, true, true };
    inventory->CTCInventoryMap::OnItemSelected(5, result[1]);
    CHECK(result[0] && !result[1] && result[2] && Only(0, 0));
    inventory->CTCInventoryMap::OnItemSelected(-1, result[1]);
    CHECK(!result[1] && Only(0, 0));
    if (g_fails) { printf("log %s\n", g_log); return 1; }
    printf("PASS_00619f30\n");
    return 0;
}
