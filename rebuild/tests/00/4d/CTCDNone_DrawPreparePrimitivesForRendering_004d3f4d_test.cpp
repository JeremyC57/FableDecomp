// Behaviour test for 0x004D3F4D CTCDNone::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&). It links the row's own object.
// The function does nothing: neither the object nor the argument changes.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>
#include "engine/CTCDNone.h"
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
    CTCDNone* none = (CTCDNone*)g_object; memset(g_blob, 0x5C, sizeof g_blob);
    none->CTCDNone::DrawPreparePrimitivesForRendering(*(const CEnginePrimitivePrepareInfo*)g_blob);
    CHECK(Only(0, 0)); for (int i = 0; i < (int)sizeof g_blob; ++i) if (g_blob[i] != 0x5C) { CHECK(!"argument changed"); break; }
    if (g_fails) { printf("log %s\n", g_log); return 1; }
    printf("PASS_004d3f4d\n");
    return 0;
}
