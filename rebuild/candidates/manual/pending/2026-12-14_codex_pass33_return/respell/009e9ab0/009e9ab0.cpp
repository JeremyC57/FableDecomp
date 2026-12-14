// Leaf: ??0CDateAndTime@@QAE@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CDATEANDTIME_CTOR
#include "engine/CDateAndTime.h"

CDateAndTime::CDateAndTime()
    : Year(0), Month(0), Day(0), Hour(0), Minute(0), Second(0), Millisecond(0)
{
}
