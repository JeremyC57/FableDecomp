// CCombatAction_RecoverFromDazed::IsOverrideableByActionOfSamePriority() const: vftable slot of CCombatAction_RecoverFromDazed (retail RTTI); answers true.
// Leaf: ?IsOverrideableByActionOfSamePriority@CCombatAction_RecoverFromDazed@@UBE_NXZ
// Naming (PLAN5 agent A, E3): was an extern "C" fastcall stand-in (@CCombatAction_RecoverFromDazed_IsOverrideableByActionOfSamePriority@4); now the member on a local polymorphic model of the retail
// class (no engine header for CCombatAction_RecoverFromDazed; the leaf touches no member or base).
class CCombatAction_RecoverFromDazed { public: virtual bool IsOverrideableByActionOfSamePriority() const; };
bool CCombatAction_RecoverFromDazed::IsOverrideableByActionOfSamePriority() const { return true; }
