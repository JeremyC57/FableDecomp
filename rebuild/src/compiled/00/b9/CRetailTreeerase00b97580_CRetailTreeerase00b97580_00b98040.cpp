// Leaf: ??1?$map@JV?$CCountedPointer@VCEngineSceneMap@@@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@3@@std@@QAE@XZ
// std::map<long, CCountedPointer<CEngineSceneMap> >::~map() -- frees the nodes through _M_erase and then the header node
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B98040, length 66 bytes.
// The body is that of stlport/fable_map.h; the outer map of the scene has the same function at 0x00B98890.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY                  // 0x00B97580
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#include "engine/CCountedPointer.h"
#include "stlport/fable_map.h"
class CEngineSceneMap;

template <class K, class V, class Compare, class A>
std::map<K, V, Compare, A>::~map()
{
}

template std::map<long, CCountedPointer<CEngineSceneMap> >::~map();
