// Leaf: ??1CEnginePrimitiveHandle@@UAE@XZ
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_FORCEINLINE_RELEASE
#include "engine/CEnginePrimitiveHandle.h"
// Fidelity: scaffolding, not retail. One use of the inline constructor makes VC7.1 emit it, with the class table and the destructors.
namespace { void* MakeOne() { return new CEnginePrimitiveHandle; } }
