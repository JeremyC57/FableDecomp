// Leaf: ?resize@?$vector@VCActivity@CTCHeroOnlineScoreboard@@V?$allocator@VCActivity@CTCHeroOnlineScoreboard@@@std@@@std@@QAEXI@Z
// CRetailVector<SThreeStringEntry>::resize(unsigned int newSize) -- grow/shrink a vector of 16-byte string triples.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0056A230, length 94 bytes.
// Manifest label "~CAIStateGroup_JackOfBladesBase" is propagated: the body is the one-argument `resize` of a
// vector whose element is {CCharString, CCharString, CCharString, bool, bool} (16 bytes: the callee @ 0x00569D90
// strides its range with `sar edi,4`); the only caller (0x00562718) resizes the vector at +0x28 of its owner to
// 0x27 entries. Callees: CCharString::CCharString() @ 0x0099E4B0 x3 and ~CCharString @ 0x0099EAE0 x3 (the default
// element's members), resize(unsigned int, const SThreeStringEntry&) @ 0x00569D90 (manifest "vector<unsigned
// int>::resize", a propagated label).
//
// Shape: STLport's `resize(n) { resize(n, T()); }`: the default element is built in a 0x10-byte frame slot
// (three string constructors, then the two bools zeroed), passed BY ADDRESS together with the count, and
// destroyed member by member in reverse order after the call. `ret 4`: one stack argument.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_MEMBERS
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_CACTIVITY_CTOR_ONE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCBase.h"
#include "engine/CCountedPointer.h"
#include "engine/CTCHeroOnlineScoreboard.h"
typedef CTCHeroOnlineScoreboard::CActivity CActivity;
extern template void std::vector<CActivity>::resize(unsigned int, const CActivity&);   // 0x00569D90
template void std::vector<CActivity>::resize(unsigned int);
