// Leaf: ?GetLevel@CAmbientCube@@QBEMXZ
// Flags: /O2 /Oy /W3
// Descriptive: ambient volume path. See PROOF.md.
#define FABLE_RETAIL_CRAMPEDPARAM_GETVALUE
#define FABLE_RETAIL_AMBIENT_EVENT_PASS32
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#include "engine/CAmbientCube.h"

float CAmbientCube::GetLevel() const
{
    return m_level.GetValue();
}
