// Behaviour test for 0x00CD3625 std::__destroy_aux<CScreenFilterSThingByPass*>: every element of [first, last) has its CScriptThing destroyed once, in order.
// Links with the row's object: the template is declared only, and the destructor that the row calls (0x004AA840) is the counting stub below.
#include <cstdio>

static int g_destroyCount = 0;
static void* g_destroyed[8];

#define FABLE_TEST_LINK_SUBJECT
#define FABLE_TEST_FIREHEART_VILLAGER_PASS33                           // CScriptThing without its table: the stub destructor stores no vftable
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
#include "engine/CScreenFilterSThingByPass.h"
CBaseClass::~CBaseClass() { }
CScriptThing::~CScriptThing() { g_destroyed[g_destroyCount++ & 7] = this; }

namespace std {
struct __false_type { };
template <class _ForwardIterator> void __fastcall __destroy_aux(_ForwardIterator first, _ForwardIterator last, const __false_type&);
}

int main()
{
    static unsigned long storage[4][4];                                // four 16-byte elements
    CScreenFilterSThingByPass* things = (CScreenFilterSThingByPass*)storage;
    std::__false_type tag;

    std::__destroy_aux<CScreenFilterSThingByPass*>(things, things + 4, tag);
    bool ok = g_destroyCount == 4;
    for (int i = 0; i < 4; ++i)
        if (g_destroyed[i] != &things[i]) ok = false;

    g_destroyCount = 0;                                                // an empty range destroys nothing
    std::__destroy_aux<CScreenFilterSThingByPass*>(things, things, tag);
    if (g_destroyCount != 0) ok = false;

    if (ok) printf("DESTROY_RANGE_OK\n");
    else printf("DESTROY_RANGE_FAIL count=%d\n", g_destroyCount);
    return ok ? 0 : 1;
}
