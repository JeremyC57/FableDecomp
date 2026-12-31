// Leaf: ??1?$_Rb_tree@JU?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@U?$_Select1st@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@2@@std@@QAE@XZ
// std::_Rb_tree<long, pair<const long, CCountedPointer<CEngineSceneMap> >, ..>::~_Rb_tree() -- frees the nodes through _M_erase 0x00B97580, sets the header node back and frees it
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B97D90, 66 bytes. The same code stands at 0x00B98040 (~map).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY                  // 0x00B97580
#include "engine/CCountedPointer.h"
#include "stlport/fable_map.h"
class CEngineSceneMap;

template std::_Rb_tree<long, std::pair<const long, CCountedPointer<CEngineSceneMap> >, std::_Select1st<std::pair<const long, CCountedPointer<CEngineSceneMap> > >, std::less<long>, std::allocator<std::pair<const long, CCountedPointer<CEngineSceneMap> > > >::~_Rb_tree();
