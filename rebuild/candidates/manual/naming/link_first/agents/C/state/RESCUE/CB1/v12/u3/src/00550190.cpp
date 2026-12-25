// Leaf: ??0CMesh@NUISystem@@QAE@J@Z
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#include "engine/NUISystem_CMesh.h"
namespace NUISystem {
CMesh::CMesh(long def)
    : CChangingStateComponent(def)
    , NoRenderNextFrame(0)
{
    GetDataFromDef();
}
}
