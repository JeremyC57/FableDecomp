// Leaf: ??1CObject@CLevelLoader@@QAE@XZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_ERASE_NOINLINE
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_NAMES_DTOR
#define FABLE_RETAIL_CLEVELLOADER
#include "engine/CLevelLoader.h"

inline CLevelLoader::CObject::~CObject() {}

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
#pragma inline_depth(0)
void ReferenceDestructor(CLevelLoader::CObject& object) { object.CLevelLoader::CObject::~CObject(); }
#pragma inline_depth()
}
