#include <cstdio>
// Behaviour model of CTCPhysicsBase::DrawGetPhysicsDebugInfo (0x006AFBF0, vtable slot 88)
static bool GDisplayPhysicsDebug;
#define FABLE_RETAIL_CTHINGPHYSICAL_DEBUGDRAW_PASS24
#include "engine/CThingPhysicalDebugInfo.h"
class CTCPhysicsBase { public:
    bool Moving, onMesh, onGround, collides, interacts, immoveable;
    virtual bool IsOnMeshSurface() const { return onMesh; } virtual bool IsOnGroundSurface() const { return onGround; }
    virtual bool CanCollideWithThings() const { return collides; } virtual bool CanInteractWithThings() const { return interacts; }
    virtual bool IsImmoveable() const { return immoveable; }
    virtual ~CTCPhysicsBase() {}
    bool DrawGetPhysicsDebugInfo(CThingPhysicalDebugInfo& out) const {
        if (GDisplayPhysicsDebug) {
            out.Moving = Moving; out.OnGround = IsOnGroundSurface(); out.OnMesh = IsOnMeshSurface();
            out.Collidable = CanCollideWithThings(); out.Interactable = CanInteractWithThings(); out.Immoveable = IsImmoveable();
            return true;
        }
        return false;
    } };
int main()
{
    for(unsigned mask=0;mask<128;++mask) {
        CTCPhysicsBase p;
        p.Moving=!!(mask&1);p.onMesh=!!(mask&2);p.onGround=!!(mask&4);
        p.collides=!!(mask&8);p.interacts=!!(mask&16);p.immoveable=!!(mask&32);
        GDisplayPhysicsDebug=!!(mask&64);
        CThingPhysicalDebugInfo f={true,true,123,true,true,true,true};
        if(p.DrawGetPhysicsDebugInfo(f)!=GDisplayPhysicsDebug || f.Type!=123) return 1;
        if(f.Moving!=(!GDisplayPhysicsDebug || p.Moving) || f.OnMesh!=(!GDisplayPhysicsDebug || p.onMesh) ||
           f.OnGround!=(!GDisplayPhysicsDebug || p.onGround) || f.Collidable!=(!GDisplayPhysicsDebug || p.collides) ||
           f.Interactable!=(!GDisplayPhysicsDebug || p.interacts) || f.Immoveable!=(!GDisplayPhysicsDebug || p.immoveable)) return 2;
    }
    std::puts("006afbf0_TEST PASS");
    return 0;
}
