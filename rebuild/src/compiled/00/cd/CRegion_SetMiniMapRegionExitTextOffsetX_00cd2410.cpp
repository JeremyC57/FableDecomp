// std::_Rb_tree_iterator<std::pair<const CCharString, CScriptGameResourceObjectScriptedThingBase>, ..>::operator++() -- step to the in-order successor, return *this
// Leaf: ??E?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@2@@std@@QAEAAU01@XZ
// Body: the shared STLport template, explicit instantiation (as the row 0x00429CEA, the same template function for other types)
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
template std::_Rb_tree_iterator<std::pair<CCharString const, CScriptGameResourceObjectScriptedThingBase>, std::_Nonconst_traits<std::pair<CCharString const, CScriptGameResourceObjectScriptedThingBase> > > & std::_Rb_tree_iterator<std::pair<CCharString const, CScriptGameResourceObjectScriptedThingBase>, std::_Nonconst_traits<std::pair<CCharString const, CScriptGameResourceObjectScriptedThingBase> > >::operator++();
