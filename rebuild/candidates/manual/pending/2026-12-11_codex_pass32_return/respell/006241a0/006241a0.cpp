// Leaf: ??1?$_Rb_tree@PAVCThing@@U?$pair@QAVCThing@@PAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@QAVCThing@@PAVCComponent@NUISystem@@@std@@@3@U?$less@PAVCThing@@@3@V?$allocator@U?$pair@QAVCThing@@PAVCComponent@NUISystem@@@std@@@3@@std@@QAE@XZ
// The original quest card map stores CThing* keys and NUISystem::CComponent* values.
#define FABLE_RETAIL_STLP_MAP
#include "fable_compiler.h"
#include "stlport/fable_map.h"

class CThing;
namespace NUISystem { class CComponent; }

namespace std {
typedef pair<CThing* const, NUISystem::CComponent*> QuestEntry;
typedef _Rb_tree<CThing*, QuestEntry, _Select1st<QuestEntry>, less<CThing*>, allocator<QuestEntry> > QuestTree;
template QuestTree::~_Rb_tree();
}
