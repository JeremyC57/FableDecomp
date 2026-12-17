// CCreatureAction_BeStunned::GetAnimDelayTime() const: vftable slot of CCreatureAction_BeStunned (retail RTTI); answers 0.
// Leaf: ?GetAnimDelayTime@CCreatureAction_BeStunned@@UBEJXZ
// Naming (PLAN5 agent A, E3): was an extern "C" fastcall stand-in (@CCreatureAction_BeStunned_GetAnimDelayTime@4); now the member on a local polymorphic model of the retail
// class (no engine header for CCreatureAction_BeStunned; the leaf touches no member or base).
class CCreatureAction_BeStunned { public: virtual long GetAnimDelayTime() const; };
long CCreatureAction_BeStunned::GetAnimDelayTime() const { return 0; }
