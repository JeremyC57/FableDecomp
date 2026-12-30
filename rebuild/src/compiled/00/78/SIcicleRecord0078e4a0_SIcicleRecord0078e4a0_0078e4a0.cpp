// CTCDivineWrath::PerCreatureInfo::PerCreatureInfo(const PerCreatureInfo& other) -- memberwise copy of the 0x18-byte record
// Leaf: ??0PerCreatureInfo@CTCDivineWrath@@QAE@ABU01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0078E4A0, length 87 bytes.
// Shape: each intelligent-pointer copy = base constructor 0x00A01B10, class table, `SetPItem(other.GetPItem())` (0x00A01B50 / 0x00A01B90); `mov eax,esi`, `ret 4`.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32   // 0x004D6915 as in Fable.exe
#include "engine/CThing.h"
#include "engine/CTCDivineWrath.h"

CTCDivineWrath::PerCreatureInfo::PerCreatureInfo(const PerCreatureInfo& other)
    : ActualCreature(other.ActualCreature), FramesToGetHit(other.FramesToGetHit), Effect(other.Effect), DefaultChannel(other.DefaultChannel)
{
}
