// Leaf: ?insert@?$map@VCCharString@@UMirroredCriminalStatus@CTCHeroStats@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@UMirroredCriminalStatus@CTCHeroStats@@@std@@@5@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@UMirroredCriminalStatus@CTCHeroStats@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@UMirroredCriminalStatus@CTCHeroStats@@@std@@@2@@2@U32@ABU?$pair@$$CBVCCharString@@UMirroredCriminalStatus@CTCHeroStats@@@2@@Z

#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CTCHeroStats.h"
#pragma optimize("s", on)
typedef std::pair<const CCharString, CTCHeroStats::MirroredCriminalStatus> TValue;
typedef std::map<CCharString, CTCHeroStats::MirroredCriminalStatus> TMap;
typedef std::_Rb_tree<CCharString, TValue, std::_Select1st<TValue>, std::less<CCharString>, std::allocator<TValue> > TTree;
template TMap::iterator TMap::insert(TMap::iterator, const TValue&);
