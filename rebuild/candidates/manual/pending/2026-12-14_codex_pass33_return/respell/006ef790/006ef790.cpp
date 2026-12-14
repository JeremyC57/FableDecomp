// Leaf: ??E?$_Rb_tree_iterator@U?$pair@$$CB_KPAVCThingCreatureBase@@@std@@U?$_Const_traits@U?$pair@$$CB_KPAVCThingCreatureBase@@@std@@@2@@std@@QAEAAU01@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
class CThingCreatureBase;
namespace std {
typedef map<unsigned __int64,CThingCreatureBase*>::const_iterator AttackerIterator;
template AttackerIterator& AttackerIterator::operator++();
}
