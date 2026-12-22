// Leaf: ?AddComponent@CEngineLayerRenderer@@QAEXPAVCEngineComponent@@@Z
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "engine/CEngineLayerRenderer.h"
void CEngineLayerRenderer::AddComponent(CEngineComponent* component)
{
    if (component)
        Components.push_back(component);
}
