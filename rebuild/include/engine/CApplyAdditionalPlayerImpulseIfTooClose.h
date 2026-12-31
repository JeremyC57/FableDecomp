#ifndef FABLE_ENGINE_CAPPLYADDITIONALPLAYERIMPULSEIFTOOCLOSE_H
#define FABLE_ENGINE_CAPPLYADDITIONALPLAYERIMPULSEIFTOOCLOSE_H
// First for_each functor of CTCPhysicsControlled::UpdateAdditionalImpulse 0x00725B70: pushes a creature that stands too close away from the player.
// Class: Ego_r.pdb type record (size 0x14, members, constructor and method types); names and access letters of Ego_r.pdb and FableWin.pdb.
// FableWin.pdb has its text in tc_physics_helpers.inl, lines 239-300 (tc_physics_controlled.obj).
#include "rebuild_abi.h"
#include "engine/C3DVector.h"
class CThing;
class CTCPhysicsBase;
class CApplyAdditionalPlayerImpulseIfTooClose {
public:
    CApplyAdditionalPlayerImpulseIfTooClose(const C3DVector& position, float radius, const CTCPhysicsBase& owner)
        : Position(position), Radius(radius), Owner(owner) { }
    void operator()(CThing* thing) const;                                // 0x00726340
#ifdef FABLE_RETAIL_CAPPLYADDITIONALPLAYERIMPULSEIFTOOCLOSE_HELPERS
    // Opt-in (row 0x00726340): expanded in it, 0.1f (0x3DCCCCCD) and 45.0f (0x42340000).
    static float FABLE_FASTCALL GetToleranceBand() { return 0.1f; }
    float GetPushRotationExtentDegrees() const { return 45.0f; }
#endif
private:
    C3DVector Position;                                                  // +0x00
    float Radius;                                                        // +0x0c
    const CTCPhysicsBase& Owner;                                         // +0x10
};
FABLE_STATIC_ASSERT_AT(27, sizeof(CApplyAdditionalPlayerImpulseIfTooClose) == 0x14);
#endif // FABLE_ENGINE_CAPPLYADDITIONALPLAYERIMPULSEIFTOOCLOSE_H
