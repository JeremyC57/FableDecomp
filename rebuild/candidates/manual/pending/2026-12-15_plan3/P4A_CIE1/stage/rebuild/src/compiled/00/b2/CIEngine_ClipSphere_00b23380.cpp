// CIEngine::ClipSphere(const C3DBoundingSphere&) const: vftable slot of CIEngine (retail RTTI); the base interface answers true.
// Leaf: ?ClipSphere@CIEngine@@UBE_NABVC3DBoundingSphere@@@Z
// Naming (PLAN5 agent A, E3): was a local stand-in class; now the engine header's retail class (FABLE_RETAIL_CIENGINE).
#define FABLE_RETAIL_CIENGINE
#include "engine/CIEngine.h"
bool CIEngine::ClipSphere(const C3DBoundingSphere&) const { return true; }
