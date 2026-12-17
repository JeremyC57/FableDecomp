// CCreatureAction_TentacleIdle::IsMovementUsingPhysics() const: vftable slot of CCreatureAction_TentacleIdle (retail RTTI); answers false.
// Leaf: ?IsMovementUsingPhysics@CCreatureAction_TentacleIdle@@UBE_NXZ
// Naming (PLAN5 agent A, E3): was an extern "C" fastcall stand-in (@CCreatureAction_TentacleIdle_IsMovementUsingPhysics@4); now the member on a local polymorphic model of the retail
// class (no engine header for CCreatureAction_TentacleIdle; the leaf touches no member or base).
class CCreatureAction_TentacleIdle { public: virtual bool IsMovementUsingPhysics() const; };
bool CCreatureAction_TentacleIdle::IsMovementUsingPhysics() const { return false; }
