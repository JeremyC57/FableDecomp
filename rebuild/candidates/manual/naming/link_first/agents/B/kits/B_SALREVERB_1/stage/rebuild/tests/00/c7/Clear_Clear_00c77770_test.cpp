// Behaviour test of 0x00C77770: links with the row's object, the callees are supplied here.
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATREVERBPARAMETERTRANSLATOR_CTOR
#include "engine/CFloatReverbParameterTranslator.h"
inline void* operator new(unsigned int, void* p) { return p; }
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail = 1; printf("check failed: line %d\n", __LINE__); } } while (0)
int main()
{
    static unsigned long block[0x30 / 4];
    memset(block, 0xAB, sizeof(block));
    CHECK(new (block) CFloatReverbParameterTranslator == (void*)block);
    for (int i = 0; i < 12; ++i) CHECK(block[i] == (i == 10 ? 0 : 0xABABABAB));
    if (g_fail) return 1;
    printf("OK_00c77770\n");
    return 0;
}
