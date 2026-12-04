#include "engine/WordWrapWideChar.h"
#include <stdio.h>

#include "rebuild_abi.h"

typedef fable_u32 (FABLE_FASTCALL *FableWordWidthCallback)(FableWordWrapWideChar value);
typedef fable_u32 (FABLE_FASTCALL *FableLineHeightCallback)();

FableWordWidthCallback GetWidthW = 0;
FableLineHeightCallback Reserved = 0;

void FABLE_FASTCALL WordWrap_SetCallback(
    FableWordWidthCallback wordWidth,
    FableLineHeightCallback lineHeight);

static fable_u32 FABLE_FASTCALL WordWidthA(FableWordWrapWideChar)
{
    return 10;
}

static fable_u32 FABLE_FASTCALL WordWidthB(FableWordWrapWideChar)
{
    return 20;
}

static fable_u32 FABLE_FASTCALL LineHeightA()
{
    return 30;
}

int main()
{
    WordWrap_SetCallback(&WordWidthA, &LineHeightA);
    if (
        GetWidthW != &WordWidthA ||
        Reserved != &LineHeightA)
    {
        return 1;
    }

    WordWrap_SetCallback(&WordWidthB, 0);
    if (
        GetWidthW != &WordWidthB ||
        Reserved != &LineHeightA)
    {
        return 1;
    }

    WordWrap_SetCallback(0, 0);
    if (
        GetWidthW != &WordWidthB ||
        Reserved != &LineHeightA)
    {
        return 1;
    }

    printf("FABLETLC_WORD_WRAP_CALLBACK_BEHAVIOR PASS\n");
    return 0;
}
