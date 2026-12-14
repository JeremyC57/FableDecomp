// CTCPhysicsStandard::CalculateNoStepsForStepBasedMovement(float speed, C3DVector& velocity_step, long& no_interaction_steps, long no_steps_already_performed) const -- split a move longer than the step size into steps: scale the step vector down to one step and return the remaining step count; a short move is one step only if it is the first and non-negligible
// Leaf: ?CalculateNoStepsForStepBasedMovement@CTCPhysicsStandard@@IBEXMAAVC3DVector@@AAJJ@Z
// Flags: /O2 /Oy /W3
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E52F0, 128 bytes (`ret 10h`; `this` unused).
// Name: Ego_r + FableWin `?CalculateNoStepsForStepBasedMovement@CTCPhysicsStandard@@IBEXMAAVC3DVector@@AAJJ@Z` (protected const, reference
//   parameters; parameter names from the PDB). Pass 33 kit g53 respelled the landed row from its row-local public pointer form
//   ?...@@QAEXMPAVC3DVector@@PAJJ@Z (NAME_FIXES) onto the shared engine/CTCPhysicsStandard.h (FABLE_RETAIL_CTCPHYSICSSTANDARD_STEP_DISTANCE_PASS32).
// Callees: _ftol @ 0x00BFEA70. Globals: the step size 0x012786A8 (0.15f; its landed descriptive spelling ?g_fStepBasedMovementStepSize@@3MA is
//   kept), the minimum moving distance ?DELTA_NOTIONAL_ZERO@@3MB 0x0129BA3C (1e-4f, shared with UpdateIsMoving 0x008E5270); 1.0f from the
//   pool 0x0122DED8.
// Shape: scale = size / distance stays on the FPU stack for the count `(long)(1.0f / scale - stepsTaken)` (fisub) and the
//   three in-place multiplies (`velocity_step *= fraction`); the short-move branch is if / else on the count store.
// Route R-LNK2005-HEADER (pass 33 kit g53): the body lives in engine/CTCPhysicsStandardCalculateNoSteps.h, because held Codex row 0x008E5880
//   expands it (retail's CTCPhysicsStandard.cpp holds both). This row emits the one pick-any COMDAT through a helper that names only its own
//   leaf (GOTCHAS nf86 / nf88; EXTRA_RULES 2026-12-08 B12A 1: a self-address helper is allowed).
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCPHYSICSSTANDARD
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_STEP_DISTANCE_PASS32
#include "engine/C3DVector.h"
#include "engine/CTCPhysicsStandard.h"
#include "engine/CTCPhysicsStandardCalculateNoSteps.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the shared body out of line as a pick-any COMDAT (retail 0x008E52F0 is that
// out-of-line copy). The member is protected, so the address is formed inside a derived helper. Internal to this TU; never called.
struct OwnerReference : CTCPhysicsStandard {
    typedef void (CTCPhysicsStandard::*OwnerFn)(float, C3DVector&, long&, long) const;
    static OwnerFn Get();
};
OwnerReference::OwnerFn OwnerReference::Get() { return &OwnerReference::CalculateNoStepsForStepBasedMovement; }
}
