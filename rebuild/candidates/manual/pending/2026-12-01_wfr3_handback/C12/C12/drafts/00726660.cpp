// std::_For_each<CThingCreatureBase**, CApplyAdditionalPlayerImpulseToPlayerIfInsideUnpushableCreature>(first, last, f) -- applies the
//   player-inside-unpushable-creature impulse functor (out-of-line operator()(CThing*) const 0x00726160) to every gathered creature and
//   returns the functor
// Leaf: ??$_For_each@PAPAVCThingCreatureBase@@VCApplyAdditionalPlayerImpulseToPlayerIfInsideUnpushableCreature@@@std@@YI?AVCApplyAdditionalPlayerImpulseToPlayerIfInsideUnpushableCreature@@PAPAVCThingCreatureBase@@0V1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00726660, 63 bytes, `ret 8`. Caller: CTCPhysicsControlled::UpdateAdditionalImpulse 0x00725B70.
// Name: Ego_r.pdb ??$_For_each@PAPAVCThingCreatureBase@@VCApplyAdditionalPlayerImpulseToPlayerIfInsideUnpushableCreature@@@std@@YI?AV1@
//   PAPAVCThingCreatureBase@@0V1@@Z (Ego_r 0x0073D380, FableWin 0x0252ABF0), the spelling the landed caller 0x00725B70 binds here.
//   The functor's operator() is the sole callee: 0x00726160 is ??RCApplyAdditionalPlayerImpulseToPlayerIfInsideUnpushableCreature@@
//   QBEXPAVCThing@@@Z (FableWin.pdb; landed row 0x00726160), so the element is CThingCreatureBase* converted to CThing* (offset 0) and
//   the functor is the 4-byte one (Ego_r.pdb layout: CTCPhysicsBase* Player); the earlier CApplyAdditionalImpulseIfInCombatAndTooClose
//   spelling (a 24-byte functor whose operator() is another address) was the propagated manifest label.
// Callee: CApplyAdditionalPlayerImpulseToPlayerIfInsideUnpushableCreature::operator()(CThing*) const @ 0x00726160.
// STLport worker `for (; first != last; ++first) f(*first); return f;`, compiled /Gr in retail so it is `__fastcall`: the functor is
// returned through the hidden pointer (ecx), `first` rides in edx, the rest on the stack. The element is pushed by value, the functor
// addressed in its argument slot. The functor keeps its user constructor (FableWin.pdb ??0...@@QAE@AAVCTCPhysicsBase@@@Z, inline): a POD
// result type would move the hidden result pointer from ecx to the stack (the landed 0x007FDA80 note).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"

class CTCPhysicsBase;
class CApplyAdditionalPlayerImpulseToPlayerIfInsideUnpushableCreature {
public:
    CTCPhysicsBase* Player;                                  // +0x00 (Ego_r.pdb layout: the only member)
    CApplyAdditionalPlayerImpulseToPlayerIfInsideUnpushableCreature(CTCPhysicsBase& player) : Player(&player) { }   // FableWin.pdb ??0 (inline)
    void operator()(CThing* thing) const;                    // 0x00726160
};

namespace std {
template <class _InputIter, class _Function>
_Function __fastcall _For_each(_InputIter __first, _InputIter __last, _Function __f)
{
    for ( ; __first != __last; ++__first)
        __f(*__first);
    return __f;
}
}
template CApplyAdditionalPlayerImpulseToPlayerIfInsideUnpushableCreature __fastcall
    std::_For_each(CThingCreatureBase**, CThingCreatureBase**, CApplyAdditionalPlayerImpulseToPlayerIfInsideUnpushableCreature);
