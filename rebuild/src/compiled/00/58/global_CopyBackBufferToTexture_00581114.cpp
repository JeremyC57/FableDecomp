// std::map<CCharString, CTCHeroStats::MirroredCriminalStatus>::map() -- an empty map
// Leaf: ??0?$map@VCCharString@@UMirroredCriminalStatus@CTCHeroStats@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@UMirroredCriminalStatus@CTCHeroStats@@@std@@@5@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00581114.
// Identity: the constructor of the owning class calls it for member CTCHeroStats::OutstandingCrimes.
// Form of the landed 0x004DFAA7.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CTCHeroStats.h"
template std::map<CCharString, CTCHeroStats::MirroredCriminalStatus>::map();
