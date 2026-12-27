#include <stdio.h>
// Links the built function. The counters are private statics of the class; the initialiser of a static member may name them, so it hands out their addresses.
#include "fable_compiler.h"
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CKEYREDEFINER_BUTTONCOUNTS
#include "fable_string.h"
#include "engine/NUISystem_CKeyRedefiner.h"

static long* g_context;
static long* g_quick;
long NUISystem::CKeyRedefiner::ContextButtonCount = (g_context = &ContextButtonCount, 111);
long NUISystem::CKeyRedefiner::QuickAccessButtonCount = (g_quick = &QuickAccessButtonCount, 222);

int main(void)
{
    if (*g_context != 111 || *g_quick != 222) {
        printf("FAIL start a=%ld b=%ld\n", *g_context, *g_quick);
        return 1;
    }
    NUISystem::CKeyRedefiner::ResetButtonCounts();
    if (*g_context == 0 && *g_quick == 0) {
        printf("OK_0x00557840\n");
        return 0;
    }
    printf("FAIL a=%ld b=%ld\n", *g_context, *g_quick);
    return 1;
}
