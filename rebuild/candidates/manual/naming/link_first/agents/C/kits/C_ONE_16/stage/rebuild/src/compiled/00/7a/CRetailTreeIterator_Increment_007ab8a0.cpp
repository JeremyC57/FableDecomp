// std::_Rb_tree_iterator<pair<const CCharString, bool> >::operator++() -- STLport 4.6: step to the next node (_Rb_global::_M_increment expanded)
// Leaf: ??E?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@_N@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@_N@std@@@2@@std@@QAEAAU01@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007AB8A0, 62 bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#include "fable_string.h"
#include "stlport/fable_map.h"
typedef std::pair<const CCharString, bool> TValue;
typedef std::_Rb_tree_iterator<TValue, std::_Nonconst_traits<TValue> > TIterator;
template TIterator& TIterator::operator++();
