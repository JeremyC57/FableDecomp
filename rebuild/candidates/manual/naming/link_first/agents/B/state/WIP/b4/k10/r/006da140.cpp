// std map<long, CDefString> tree -- STLport 4.6 _tree.h iterator pre-decrement (_Rb_global::_M_decrement expanded)
// Leaf: ??F?$_Rb_tree_iterator@U?$pair@$$CBJVCDefString@@@std@@U?$_Const_traits@U?$pair@$$CBJVCDefString@@@std@@@2@@std@@QAEAAU01@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006DA140, 79 bytes.
// Identity: callers GetSoundCriteriaStringFromMap 006d75c0 (Ego_r: parameter `const map<long,CDefString>&`), GetOnHitSoundIntensity 006d86d0 (const member, CHeroExperienceDef.SoundIntensityThresholds) and the unlanded reverse_iterator operator* 006da190: const_iterator
// Model: the shared stlport/fable_map.h and the element type's shared header; the explicit instantiation emits the member as its own COMDAT.
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CDefString.h"
#include "stlport/fable_map.h"
template std::_Rb_tree_iterator<std::pair<long const, CDefString >, std::_Const_traits<std::pair<long const, CDefString > > >& std::_Rb_tree_iterator<std::pair<long const, CDefString >, std::_Const_traits<std::pair<long const, CDefString > > >::operator--();
