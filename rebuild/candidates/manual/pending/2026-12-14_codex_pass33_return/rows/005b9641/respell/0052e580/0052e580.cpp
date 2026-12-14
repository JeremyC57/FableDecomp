// Leaf: ?ConvertVector@CUIScreenUnitConverter@NUISystem@@SI?AVC2DVector@@V3@@Z
// Flags: /O2 /Oy /W3
// Original release and debug tc_inventory_clothing.obj both have fInlSpec for this method.
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CUISCREENUNITCONVERTER_ORIGINAL_DIMENSIONS
#define FABLE_RETAIL_CUISCREENUNITCONVERTER_VECTOR
#define FABLE_RETAIL_CUISCREENUNITCONVERTER_VECTOR_INLINE
#include "engine/C2DVector.h"
#include "engine/NUISystem_CUIScreenUnitConverter.h"

namespace {
// Fidelity: scaffolding, not retail. The isolated owner's reference names only this inline member.
static C2DVector (__fastcall &StandaloneConvertVectorDefinition)(C2DVector) = NUISystem::CUIScreenUnitConverter::ConvertVector;
}
