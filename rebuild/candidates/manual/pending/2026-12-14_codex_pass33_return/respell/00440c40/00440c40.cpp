// Leaf: ??1?$vector@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@QAE@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CEnginePrimitiveHandle.h"
#include "stlport/fable_containers.h"

template std::vector<CEnginePrimitiveHandle>::~vector();
