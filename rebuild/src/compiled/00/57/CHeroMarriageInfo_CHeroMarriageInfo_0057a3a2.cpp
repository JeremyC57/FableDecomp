// CHeroMarriageInfo::CHeroMarriageInfo(const CHeroMarriageInfo&) -- memberwise copy of a marriage record (two 64-bit ids, the state, the gay-marriage flag)
// Leaf: ??0CHeroMarriageInfo@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0057A3A2, 43 bytes, thiscall, `ret 4`, returns this.
// Callers: the STLport helpers and members of vector<CHeroMarriageInfo>: 0x0057F24E, 0x0057F2D1, 0x00580928 and 0x0058044A.
// Layout: engine/CHeroMarriageInfo.h (24 bytes): WifeUID +0x00, MaritalHomeUID +0x08, State +0x10, GayMarriage +0x14.
// Form: the shared header's inline constructor; the instantiation of _Construct below only makes the compiler emit it (scaffolding, not retail).
#define FABLE_RETAIL_CHEROMARRIAGEINFO_STATE
#define FABLE_RETAIL_CHEROMARRIAGEINFO_COPY_CTOR_BODY
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#include "engine/CHeroMarriageInfo.h"
template void std::_Construct<CHeroMarriageInfo, CHeroMarriageInfo>(CHeroMarriageInfo*, const CHeroMarriageInfo&);
