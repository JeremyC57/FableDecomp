// 006f50b0 std::_Rb_tree::erase
// std::_Rb_tree<unsigned64,pair<constunsigned64,CCombatantInfo> >::erase key
// Leaf: ?erase@?$_Rb_tree@_KU?$pair@$$CB_KUCCombatantInfo@@@std@@U?$_Select1st@U?$pair@$$CB_KUCCombatantInfo@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KUCCombatantInfo@@@std@@@2@@std@@QAEIAB_K@Z
// Shape: STLport 4.6 _tree.c `size_type erase(const key_type&)`: equal_range, distance and erase(first, last) are called (stlport/fable_map.h). The other bodies are in
//   sight; the copies the object holds of them equal their homes.
// Flags:
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27   // pick-any: _Rb_global<bool>::_M_increment 0x004292C0 is size code
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#define FABLE_RETAIL_STLP_DISTANCE_INPUT_NOINLINE
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CCombatantInfo.h"
typedef std::pair<const unsigned __int64, CCombatantInfo> _V;
template size_t std::_Rb_tree<unsigned __int64, _V, std::_Select1st<_V>, std::less<unsigned __int64>, std::allocator<_V> >::erase(const unsigned __int64&);
