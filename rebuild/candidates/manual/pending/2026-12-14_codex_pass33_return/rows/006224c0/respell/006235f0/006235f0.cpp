// Leaf: ??F?$_Rb_tree_iterator@U?$pair@QAVCThing@@PAVCComponent@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@QAVCThing@@PAVCComponent@NUISystem@@@std@@@2@@std@@QAEAAU01@XZ
// Flags: /Gr
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#include "stlport/fable_map.h"
class CThing; namespace NUISystem { class CComponent; }
typedef std::pair<CThing* const,NUISystem::CComponent*> QuestEntry;
typedef std::_Rb_tree_iterator<QuestEntry,std::_Nonconst_traits<QuestEntry> > QuestIterator;
template QuestIterator& QuestIterator::operator--();
