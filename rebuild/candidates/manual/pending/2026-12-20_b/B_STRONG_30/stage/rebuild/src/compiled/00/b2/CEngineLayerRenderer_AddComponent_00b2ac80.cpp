// Leaf: ?AddComponent@CEngineLayerRenderer@@QAEXPAVCEngineComponent@@@Z
// Link-first (strong-copy rows, 2026-12-22): the growth path is STLport's own vector<CEngineComponent*>::_M_insert_overflow 0x00B292B0 from the shared
//   headers (called out of line), where the row had a stand-in.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "engine/CEngineLayerRenderer.h"
void CEngineLayerRenderer::AddComponent(CEngineComponent* component)
{
    if (component)
        Components.push_back(component);
}
