// std::find(first, last, name) over std::list<CTCHeroOnlineScoreboard::CClanMember> -- STLport 4.6: the front end of __find 0x00567240
// Leaf: ??$find@U?$_List_iterator@VCClanMember@CTCHeroOnlineScoreboard@@U?$_Nonconst_traits@VCClanMember@CTCHeroOnlineScoreboard@@@std@@@std@@VCWideString@@@std@@YI?AU?$_List_iterator@VCClanMember@CTCHeroOnlineScoreboard@@U?$_Nonconst_traits@VCClanMember@CTCHeroOnlineScoreboard@@@std@@@0@U10@0ABVCWideString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00567A40, 123 bytes.
// Caller: CTCHeroOnlineScoreboard::DisplayScoreboardGUI 0x00563920. Callee: std::__find 0x00567240.
#define FABLE_RETAIL_CWIDESTRINGDATA_EQ_DIRECT
#define FABLE_RETAIL_STLP_CHAR_TRAITS_COMPARE_INLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_INPUT_NOINLINE_FORWARDER
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_MEMBERS
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_map.h"
#include "engine/CTCHeroOnlineScoreboard.h"
typedef std::list<CTCHeroOnlineScoreboard::CClanMember>::iterator TMemberIterator;
template TMemberIterator __fastcall std::find<TMemberIterator, CWideString>(TMemberIterator, TMemberIterator, const CWideString&);
