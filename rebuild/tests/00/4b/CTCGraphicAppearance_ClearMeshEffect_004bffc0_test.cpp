// Test for 0x004BFFC0 NGraphicAppearance::CTCGraphicAppearance::ClearHighlighted(void* owner): links the row object and checks that the
// call reaches ClearMeshEffect with the same this and the same owner key, once per call (the retail body is a tail jump to 0x004BFE20).
// ClearMeshEffect is modelled here (the real body is the landed row 0x004BFE20): it records its arguments.
// The defines differ from the row's on purpose: CARD_HIGHLIGHT_UPDATE_PASS32 declares ClearHighlighted out of line here, so the call can only
// resolve to the row object's copy (the self-contained link fails). Using the row's ORIGINAL_CURSOR_HELPERS here would test the header's
// inline copy instead of the row.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_HIGHLIGHT
#define FABLE_RETAIL_CARD_HIGHLIGHT_UPDATE_PASS32
#include <stdio.h>
#include "engine/ETCInterfaceType.h"
#include "engine/CRGBColour.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"

static int g_calls;
static void* g_this;
static void* g_owner;

void NGraphicAppearance::CTCGraphicAppearance::ClearMeshEffect(void* owner)
{
    ++g_calls;
    g_this = this;
    g_owner = owner;
}

int main(void)
{
    static char storage[4][0x200];
    void* owners[5] = { 0, storage[3], (void*)0x1234, (void*)-1, storage };
    int failures = 0;
    int cases = 0;
    for (int i = 0; i < 3; ++i)
    {
        NGraphicAppearance::CTCGraphicAppearance* appearance = (NGraphicAppearance::CTCGraphicAppearance*)storage[i];
        for (int j = 0; j < 5; ++j)
        {
            int before = g_calls;
            g_this = 0;
            g_owner = (void*)0xDEAD;
            appearance->ClearHighlighted(owners[j]);
            ++cases;
            if (g_calls != before + 1 || g_this != appearance || g_owner != owners[j])
            {
                ++failures;
                printf("FAIL case %d/%d\n", i, j);
            }
        }
    }
    if (failures)
    {
        printf("004bffc0 FAIL %d of %d\n", failures, cases);
        return 1;
    }
    printf("PASS_004bffc0 (%d cases)\n", cases);
    return 0;
}
