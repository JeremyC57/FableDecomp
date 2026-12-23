// std::_Rb_tree of std::map<long, std::map<long, CCountedPointer<CEngineSceneMap> > >::~_Rb_tree() -- STLport 4.6 _tree.h ~_Rb_tree(): clear(), then the base frees the header node
// Leaf: ??1?$_Rb_tree@JU?$pair@$$CBJV?$map@JV?$CCountedPointer@VCEngineSceneMap@@@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@3@@std@@@std@@U?$_Select1st@U?$pair@$$CBJV?$map@JV?$CCountedPointer@VCEngineSceneMap@@@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@3@@std@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJV?$map@JV?$CCountedPointer@VCEngineSceneMap@@@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCEngineSceneMap@@@@@std@@@3@@std@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B98800; unreferenced in retail (no call, no data).
// Identity: it calls 0x00B98350, the _M_erase of the tree of std::map<long, std::map<long, CCountedPointer<CEngineSceneMap> > > (landed _M_insert 0x00B983D0 and insert_unique 0x00B985D0).
// Order (ruling RC1): the twin 0x00B98890 has the same body and the same callee; the lower one is the tree's destructor, the higher one the container's. Best-guess name
//   (descriptive_names.tsv line, basis one-source:callee-tree).
// Was a shared stand-in name (~CRetailTree_erase00b98350).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY                  // 0x00B98350
#include "engine/CCountedPointer.h"
#include "stlport/fable_map.h"
class CEngineSceneMap;

typedef std::pair<const long, std::map<long, CCountedPointer<CEngineSceneMap> > > Value;
template std::_Rb_tree<long, Value, std::_Select1st<Value>, std::less<long>, std::allocator<Value> >::~_Rb_tree();
