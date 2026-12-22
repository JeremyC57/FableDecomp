// std::map<long, CEnginePrimitiveHandle>::map() -- an empty map
// Leaf: ??0?$map@JVCEnginePrimitiveHandle@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E76DF.
// Identity: the constructor of the owning class calls it for member CTCInventoryClothing::MorphPrimitiveHandles.
// Form of the landed 0x004DFAA7.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_map.h"
#include "engine/CEnginePrimitiveHandle.h"
template std::map<long, CEnginePrimitiveHandle>::map();
