// public: void __thiscall CEngineSubPrimitiveRenderer::ClearType(enum ESubPrimitiveType)
// Leaf: ?ClearType@CEngineSubPrimitiveRenderer@@QAEXW4ESubPrimitiveType@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B847B0.
#define FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_ADD
#define FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_GETCOUNT_CLEARTYPE
#define FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_CTOR
#define FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_DELETELIST_ONE
#define FABLE_RETAIL_CARRAY
#include "engine/CArray.h"
class CEngineSubPrimitiveBase;
#include "engine/CEngineSubPrimitiveRenderer.h"
void CEngineSubPrimitiveRenderer::ClearType(ESubPrimitiveType type)
{
    DeleteList(SubPrimitiveLists[type].Elements);
}
