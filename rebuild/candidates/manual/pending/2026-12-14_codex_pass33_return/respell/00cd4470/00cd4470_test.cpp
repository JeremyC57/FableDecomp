#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CTIMER_ORIGINAL_ACCESS
#include "fable_compiler.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CTimer.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

CGameScriptInterfaceBase* pDSTGame;

namespace {
long expected;
int calls, errors;
void FABLE_FASTCALL Record(void* game, void*, long index)
{
    if (game != pDSTGame || index != expected) ++errors;
    ++calls;
}
}

int main()
{
    void* slots[917] = {0};
    slots[88] = reinterpret_cast<void*>(&Record);
    void** table = slots;
    pDSTGame = reinterpret_cast<CGameScriptInterfaceBase*>(&table);
    for (long i=0; i<8192; ++i) {
        expected = static_cast<long>(i*2654435761UL);
        long handle = expected;
        reinterpret_cast<CTimer*>(&handle)->~CTimer();
        if (errors || calls != i+1 || handle != expected) return 1;
    }
    puts("00cd4470_TEST PASS");
    return 0;
}
