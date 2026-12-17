// CCreatureAction_JackGetUp::IsToEvadeAllHits() const: vftable slot of CCreatureAction_JackGetUp (retail RTTI); answers true.
// Leaf: ?IsToEvadeAllHits@CCreatureAction_JackGetUp@@UBE_NXZ
// Naming (PLAN5 agent A, E3): was an extern "C" fastcall stand-in (@CCreatureAction_JackGetUp_IsToEvadeAllHits@4); now the member on a local polymorphic model of the retail
// class (no engine header for CCreatureAction_JackGetUp; the leaf touches no member or base).
class CCreatureAction_JackGetUp { public: virtual bool IsToEvadeAllHits() const; };
bool CCreatureAction_JackGetUp::IsToEvadeAllHits() const { return true; }
