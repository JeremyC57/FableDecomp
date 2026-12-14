// Leaf: ?insert@?$map@JVCEnginePrimitiveHandle@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@@2@U32@ABU?$pair@$$CBJVCEnginePrimitiveHandle@@@2@@Z
// Flags: /Gr /Os
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_COPY_DECL
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CEnginePrimitiveHandle.h"
#include "stlport/fable_map.h"
namespace std {
typedef map<long,CEnginePrimitiveHandle> HandleMap;
template HandleMap::iterator HandleMap::insert(HandleMap::iterator,const HandleMap::value_type&);
}
