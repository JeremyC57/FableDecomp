// C3DVector::Interpolate returns this vector plus its scaled displacement to the target.
// Leaf: ?Interpolate@C3DVector@@QBE?BV1@ABV1@M@Z
// The debug tc_graphic_appearance.obj emits the const-return member.
#ifdef FABLE_PORTABLE
// CIEngine names EEnginePrimitiveStatIndex before the appearance file reaches
// its owning header. Use that header and the appearance unit's original class selections.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#include "engine/CEnginePersistentPrimitiveBase.h"
#endif
#include "../src/compiled/00/4b/NGraphicAppearanceCTCGraphicAppearance_RefreshPrimitivePos_004bc340.cpp"
