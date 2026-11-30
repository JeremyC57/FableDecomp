// behaviour test for 0x00646567 NPlayerGui::CDraw2DText::ClearPrimitivesIfNecessary(): when Drawing (+0x18) is clear the text-primitive
// list (+0x28) is cleared, then the base CDrawBase::ClearPrimitivesIfNecessary runs on `this`; when Drawing is set only the base runs.
// HP22 (2026-11-30, R490-3): the row's symbol moved to the member on engine/NPlayerGui_CDraw2DText.h, so the test binds the same
// declarations; the two callees are test-local definitions (the list clear's explicit specialization and the base member).
#include <cstdio>
#include <string.h>
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDraw2DText.h"

static int g_clear_called = 0;
static int g_base_called = 0;
static void* g_clear_this = 0;
static void* g_base_this = 0;

template<> void std::_List_base<CEnginePrimitive2DText, std::allocator<CEnginePrimitive2DText> >::clear() { g_clear_called++; g_clear_this = this; }
void NPlayerGui::CDrawBase::ClearPrimitivesIfNecessary() { g_base_called++; g_base_this = this; }

int main()
{
    static unsigned long storage[0x2c / 4];
    unsigned char* raw = (unsigned char*)storage;
    NPlayerGui::CDraw2DText* o = (NPlayerGui::CDraw2DText*)raw;

    // case: Drawing == 0 -> the list is cleared, then the base runs
    memset(storage, 0, sizeof(storage));
    g_clear_called = g_base_called = 0; g_clear_this = g_base_this = 0;
    o->NPlayerGui::CDraw2DText::ClearPrimitivesIfNecessary();
    bool ok1 = (g_clear_called == 1) && (g_base_called == 1) && (g_clear_this == raw + 0x28) && (g_base_this == raw);

    // case: Drawing != 0 -> the list is left alone, the base still runs
    raw[0x18] = 1;
    g_clear_called = g_base_called = 0; g_clear_this = g_base_this = 0;
    o->NPlayerGui::CDraw2DText::ClearPrimitivesIfNecessary();
    bool ok2 = (g_clear_called == 0) && (g_base_called == 1) && (g_base_this == raw);

    if (ok1 && ok2 && sizeof(NPlayerGui::CDraw2DText) == 0x2c) printf("00646567_TEST PASS\n");
    else printf("FAIL c=%d b=%d\n", g_clear_called, g_base_called);
    return 0;
}
