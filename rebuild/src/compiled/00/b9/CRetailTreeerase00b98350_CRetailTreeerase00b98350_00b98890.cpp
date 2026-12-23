// std::map<long, std::map<long, CCountedPointer<CEngineSceneMap> > >::~map() -- STLport 4.6 _map.h: the implicit destructor, ~_Rb_tree expanded (clear, free the header node)
// Leaf: ??1?$map@JV?$map@JV?$CCountedPointer@VCEngineSceneMap@@@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@3@@std@@U?$less@J@2@V?$allocator@U?$pair@$$CBJV?$map@JV?$CCountedPointer@VCEngineSceneMap@@@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@3@@std@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B98890; unreferenced in retail (no call, no data).
// Identity: it calls 0x00B98350, the _M_erase of the tree of std::map<long, std::map<long, CCountedPointer<CEngineSceneMap> > > (landed _M_insert 0x00B983D0 and insert_unique 0x00B985D0).
// Order (ruling RC1): the twin 0x00B98800 has the same body and the same callee; the lower one is the tree's destructor, the higher one the container's. FableWin.pdb has the name.
// Was a shared stand-in name (~CRetailTree_erase00b98350).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY                  // 0x00B98350
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#include "engine/CCountedPointer.h"
#include "stlport/fable_map.h"
class CEngineSceneMap;

template <class K, class V, class Compare, class A>
std::map<K, V, Compare, A>::~map()
{
}

template std::map<long, std::map<long, CCountedPointer<CEngineSceneMap> > >::~map();
