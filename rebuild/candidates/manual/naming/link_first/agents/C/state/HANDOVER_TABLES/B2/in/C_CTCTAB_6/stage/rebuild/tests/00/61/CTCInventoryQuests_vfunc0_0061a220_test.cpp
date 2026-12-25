// Behaviour test for 0x0061A220 CTCInventoryQuests::GetScreenName() const. It links the row's own object.
// From the code in Fable.exe: the text number at +0x1ec of the definition at +0x68 goes to GetInventoryText of the same object, whose string is returned; a counted copy of the definition is held for the call and given back, and slot 1 runs only for the last reference.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#define FABLE_RETAIL_CTCINVENTORYBASE_PDEF
#define FABLE_RETAIL_CTCINVENTORYBASE_GETPDEF_INLINE
#define FABLE_RETAIL_CINVENTORYDEF_FULL
#define FABLE_RETAIL_CINVENTORYDEF_BASE_ENUMS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCINVENTORYQUESTS_MEMBERS
#define FABLE_RETAIL_CTCINVENTORYQUESTS_QUESTLIST
#define FABLE_RETAIL_VT_CTCINVENTORYQUESTS
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/C2DVector.h"
#include "engine/CDefPointer.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CInventoryDef.h"
#include "engine/CTCInventoryQuests.h"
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
struct Def { virtual void First() { } virtual void Delete() { strcat(g_log, "deleted "); } long references; unsigned char body[0x400]; } g_def;
static bool g_last;
CWideString::CWideString(const CWideString& other) { At<void*>(this, 0) = At<void*>((void*)&other, 0); }
CWideString::~CWideString() { }
CWideString NInventory::CTCInventoryBase::GetInventoryText(long text) const
{
    CHECK((void*)this == (void*)g_object && g_def.references == 2); sprintf(g_log + strlen(g_log), "text%ld ", text); if (g_last) g_def.references = 1;
    static void* words = g_blob; return *(CWideString*)&words;
}
int main()
{
    memset(g_object, 0xAB, sizeof g_object);
    CTCInventoryQuests* quests = (CTCInventoryQuests*)g_object; At<void*>(g_object, 0x68) = &g_def; g_def.references = 1; At<long>(&g_def, 0x1ec) = 4711;
    { CWideString name = quests->CTCInventoryQuests::GetScreenName(); CHECK(At<void*>(&name, 0) == g_blob); }
    CHECK(strcmp(g_log, "text4711 ") == 0 && g_def.references == 1 && Only(0x68, 0x6c));
    g_log[0] = 0; g_last = true; quests->CTCInventoryQuests::GetScreenName(); CHECK(strcmp(g_log, "text4711 deleted ") == 0);
    if (g_fails) { printf("log %s\n", g_log); return 1; }
    printf("0061a220_TEST PASS\n");
    return 0;
}
