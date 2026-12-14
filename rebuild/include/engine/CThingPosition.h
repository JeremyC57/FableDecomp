#ifdef FABLE_RETAIL_CTHING_POSITION_OWNER_PASS33
#ifndef FABLE_ENGINE_CTHINGPOSITION_H
#define FABLE_ENGINE_CTHINGPOSITION_H
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
// GetPos at 004C73D0 returns the reference to PhysicsTC's current position.
// Use the original physics accessor, with neither a second layout nor a copy.
inline const C3DVector& CThing::GetPos() const
{
    return PhysicsTC->GetPosition();
}
#endif
#endif
