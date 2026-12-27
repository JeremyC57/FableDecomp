// Behaviour test for 0x005D9380 CTCInventoryItem::OnCreate(). It links the row's own object.
// From the code in Fable.exe: the definition at +0x70 of the thing is asked for its sub-definition, with the address +0xc of the item; a counted copy of the definition is held for the call and given back, and slot 1 of the definition runs only when that was the last reference.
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
#include "engine/CThingBaseDef.h"
#include "engine/CTCInventoryItem.h"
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
struct Def { virtual void First() { } virtual void Delete() { strcat(g_log, "deleted "); } long references; } g_def;
static bool g_last;
template<> bool CDefClassBase::GetSubDef<CInventoryItemDef>(CDefPointer<const CInventoryItemDef>* out) const
{
    CHECK((void*)this == (void*)&g_def && g_def.references == 2); Log("sub", out); *(void**)out = g_blob; if (g_last) g_def.references = 1; return true;
}
int main()
{
    memset(g_object, 0xAB, sizeof g_object);
    CTCInventoryItem* item = (CTCInventoryItem*)g_object; At<void*>(g_object, 4) = g_thing; At<void*>(g_thing, 0x70) = &g_def; g_def.references = 1;
    item->CTCInventoryItem::OnCreate();
    CHECK(strcmp(g_log, "subc ") == 0 && g_def.references == 1 && At<void*>(g_object, 0xc) == g_blob && Only(4, 0x10) && g_object[8] == 0xAB);
    g_log[0] = 0; g_last = true; item->CTCInventoryItem::OnCreate();
    CHECK(strcmp(g_log, "subc deleted ") == 0 && g_def.references == 0);
    if (g_fails) { printf("log %s\n", g_log); return 1; }
    printf("005d9380_TEST PASS\n");
    return 0;
}
