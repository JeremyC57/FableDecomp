// StreamReader deleting destructor (slot 0 of 0x012B4F9C), the destructor inline.
// Leaf: ??_GStreamReader@@UAEPAXI@Z
// Naming (R1, 2026-12-24): the self was ??_GStreamReader@@UAEPAXI@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C34710, oracle length 36 bytes.
#include "libpk/CPKRiffReader.h"
namespace {
StreamReader* MakeOne()
{
    return new StreamReader;
}
}
