#ifndef FABLE_ENGINE_CAPPLYADDITIONALPLAYERIMPULSETOPLAYERIFINSIDEUNPUSHABLECREATURE_H
#define FABLE_ENGINE_CAPPLYADDITIONALPLAYERIMPULSETOPLAYERIFINSIDEUNPUSHABLECREATURE_H
// Second for_each functor of CTCPhysicsControlled::UpdateAdditionalImpulse 0x00725B70: pushes the player out of a creature that cannot be pushed.
// Class: Ego_r.pdb type record (size 4, member, constructor and method types); names and access letters of Ego_r.pdb and FableWin.pdb.
#include "rebuild_abi.h"
class CThing;
class CTCPhysicsBase;
class CApplyAdditionalPlayerImpulseToPlayerIfInsideUnpushableCreature {
public:
    CApplyAdditionalPlayerImpulseToPlayerIfInsideUnpushableCreature(CTCPhysicsBase& player) : Player(player) { }
    void operator()(CThing* thing) const;                                // 0x00726160
private:
#ifdef FABLE_RETAIL_CAPPLYADDITIONALPLAYERIMPULSETOPLAYER_HELPERS
    float GetPushRotationExtentDegrees() const { return 30.0f; }         // opt-in (row 0x00726160): expanded there, push 41F00000h
#endif
    CTCPhysicsBase& Player;                                              // +0x00
};
FABLE_STATIC_ASSERT_AT(19, sizeof(CApplyAdditionalPlayerImpulseToPlayerIfInsideUnpushableCreature) == 4);
#endif // FABLE_ENGINE_CAPPLYADDITIONALPLAYERIMPULSETOPLAYERIFINSIDEUNPUSHABLECREATURE_H
