// Leaf: ??0CHeroMarriageInfo@@QAE@ABV0@@Z
#define FABLE_RETAIL_CHEROMARRIAGEINFO_STATE
#define FABLE_RETAIL_CHEROMARRIAGEINFO_COPY_CTOR
#pragma optimize("s", on)
#include "engine/CHeroMarriageInfo.h"
CHeroMarriageInfo::CHeroMarriageInfo(const CHeroMarriageInfo& other)
    : WifeUID(other.WifeUID), MaritalHomeUID(other.MaritalHomeUID), State(other.State), GayMarriage(other.GayMarriage) { }
