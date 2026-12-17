// CEngineInternalPrimitiveBase::AddChildPrimitive(const CEnginePrimitive&, unsigned long): vftable slot of CEngineInternalPrimitiveBase (retail RTTI); the base has no children and answers 0.
// Leaf: ?AddChildPrimitive@CEngineInternalPrimitiveBase@@UAEKABVCEnginePrimitive@@K@Z
// Naming (PLAN5 agent A, E3): was a stand-in member (?M@C_00b8fd90@@QAEKHH@Z) on a local model; now the member declared in engine/CEngineInternalPrimitiveBase.h.
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CEngineInternalPrimitiveBase.h"
unsigned long CEngineInternalPrimitiveBase::AddChildPrimitive(const CEnginePrimitive&, unsigned long)
{
    return 0;
}
