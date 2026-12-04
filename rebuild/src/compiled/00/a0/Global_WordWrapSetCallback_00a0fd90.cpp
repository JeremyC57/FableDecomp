// Leaf: ?WordWrap_SetCallback@@YIXP6II_W@ZP6IIXZ@Z
#include "engine/WordWrapWideChar.h"
#include "rebuild_abi.h"

typedef fable_u32 (FABLE_FASTCALL *FableWordWidthCallback)(FableWordWrapWideChar value);
typedef fable_u32 (FABLE_FASTCALL *FableLineHeightCallback)();

extern FableWordWidthCallback GetWidthW;
extern FableLineHeightCallback Reserved;

void FABLE_FASTCALL WordWrap_SetCallback(
    FableWordWidthCallback wordWidth,
    FableLineHeightCallback lineHeight)
{
    if (wordWidth != 0)
    {
        GetWidthW = wordWidth;
    }
    if (lineHeight != 0)
    {
        Reserved = lineHeight;
    }
}
