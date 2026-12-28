// Behaviour test for 0x004EC0B3, CCardDef::Transfer, linked with the row's object: which function of the context is called for which offset, in this order, each on the
// context that was given.
// The headers with the switches of the row.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPERSISTCONTEXT
#include "engine/CCardDef.h"
#include "engine/CPersistContext.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

// Every call the function makes is written down as text and compared with what is wanted.
static char g_log[2048];
static void Note(const char* text, ...)
{
    size_t used = strlen(g_log); if (used > sizeof g_log - 80) return;
    va_list list; va_start(list, text); _vsnprintf(g_log + used, sizeof g_log - used - 1, text, list); va_end(list);
}

static unsigned long g_def[21], g_keep[21];
static char g_context;
static void Told(const char* what, const void* context, const void* field) { Note("%s %x; ", context == &g_context ? what : "wrong context", (int)((const char*)field - (const char*)g_def)); }
template<> void CPersistContext::Transfer<long>(long& field) { Told("long", this, &field); }
extern "C" void __fastcall Run(void* self, int, void* context);
#pragma comment(linker, "/alternatename:@Run@12=?Transfer@CCardDef@@UAEXAAVCPersistContext@@@Z")

int main()
{
    static const char want[] =
        "long 3c; "   // CardName
        "long 40; "   // CardVal
        ;
    memset(g_def, 0x5a, sizeof g_def); memcpy(g_keep, g_def, sizeof g_def);
    Run(g_def, 0, &g_context);
    if (strcmp(g_log, want) != 0) { printf("FAIL calls: %s\n", g_log); return 1; }
    if (memcmp(g_def, g_keep, sizeof g_def) != 0) { printf("FAIL write to the definition\n"); return 1; }
    printf("PASS_004ec0b3\n");
    return 0;
}
