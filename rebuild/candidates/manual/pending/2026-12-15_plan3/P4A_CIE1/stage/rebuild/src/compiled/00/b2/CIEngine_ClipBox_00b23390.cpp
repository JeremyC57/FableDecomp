// CIEngine::ClipBox(const C3DBoundingBox&) const: vftable slot of CIEngine (retail RTTI); the base interface answers true.
// Leaf: ?ClipBox@CIEngine@@UBE_NABVC3DBoundingBox@@@Z
// Naming (PLAN5 agent A, E3): was a local stand-in class; now the engine header's retail class (FABLE_RETAIL_CIENGINE).
#define FABLE_RETAIL_CIENGINE
#include "engine/CIEngine.h"
bool CIEngine::ClipBox(const C3DBoundingBox&) const { return true; }
