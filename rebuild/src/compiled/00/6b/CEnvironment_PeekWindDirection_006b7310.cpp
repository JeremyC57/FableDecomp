// CEnvironment::PeekWindDirection() const: vftable slot of CEnvironment 0x0125D538 (retail RTTI); returns GameTickState.WindDirection.
// Leaf: ?PeekWindDirection@CEnvironment@@UBEABVC3DVector@@XZ
// Naming (PLAN5 agent A, E3): was a local stand-in class returning &this[+offset]; written as 0x006B7320 PeekWindSpeed is (engine header, same opt-ins).
#include "fable_compiler.h"
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CENVIRONMENT
#define FABLE_RETAIL_CENVIRONMENT_TICKSTATES
#define FABLE_RETAIL_CENVIRONMENT_SPELLEFFECTINTERFACE
#define FABLE_RETAIL_CENVIRONMENT_VIRTUALS
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CIDRAWENVIRONMENTPARAMS_SCREENEFFECTS
#define FABLE_RETAIL_CMATRIX3X4
#include "rebuild_abi.h"
#include "engine/C3DVector.h"
#include "engine/CMatrix3x4.h"
#include "engine/CEnvironment.h"

const C3DVector& CEnvironment::PeekWindDirection() const
{
    return GameTickState.WindDirection;
}
