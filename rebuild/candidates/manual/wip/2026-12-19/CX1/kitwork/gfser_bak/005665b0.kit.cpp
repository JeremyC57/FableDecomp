// GFSerialiseVectorBinaryOut(CDataOutputStream& out, std::vector<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity>& v) -- write the element count, then every element as a long
// Leaf: ??$GFSerialiseVectorBinaryOut@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@@YIXAAVCDataOutputStream@@AAV?$vector@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@V?$allocator@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005665B0, 55 bytes, `__fastcall` (stream in ecx, vector in edx), plain `ret`.
// Identity (proven): its only caller is 0x00569F20, bound as CPersistContext::Transfer<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity>(const char*, vector<...>&) (the manifest's CQuestActivityRecord label is propagated); the element is that enum vector's (4 bytes, written as a long).
// Callees: CDataOutputStream::WriteSLONG(long) 0x00993EB0 (count, then each element).
// Shape: the shared template body in engine/CPersistContext.h (opt-in FABLE_RETAIL_GFSERIALISEVECTORBINARYOUT_BODY, CX1 kit GFSER_1): a
//   CPersistTraits<T> local, the count as a long, then traits.TransferBinaryOut(stream, element) per element (the enum traits write the
//   value with WriteSLONG; STLport operator[] re-reads _M_start every pass, `mov eax,[ebx]`); this row is the explicit instantiation for its T.
#define FABLE_RETAIL_GFSERIALISEVECTORBINARYOUT_BODY
#include "engine/CDataOutputStream.h"
#include "stlport/fable_containers.h"
class CTCHeroOnlineScoreboard {
public:
    enum EOnlineScoreboardActivity { ONLINE_SCOREBOARD_ACTIVITY_NONE = 0 };
};
#include "engine/CPersistContext.h"
template void FABLE_FASTCALL GFSerialiseVectorBinaryOut<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity>(CDataOutputStream& stream, std::vector<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity>& value);
