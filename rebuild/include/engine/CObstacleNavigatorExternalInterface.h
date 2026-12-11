#ifndef FABLE_ENGINE_COBSTACLENAVIGATOREXTERNALINTERFACE_H
#define FABLE_ENGINE_COBSTACLENAVIGATOREXTERNALINTERFACE_H
// Ego_r layout, retail base RTTI and the complete table at 01241D04.
// The retail vector is 12 bytes. Obstacle and DummyAgentList are at +4 and +8.
#include "engine/CNavigatorExternalInterface.h"
#include "rebuild_abi.h"
class CThing;
class CObstacleNavigatorExternalInterface : public CNavigatorExternalInterface {
public:
    CObstacleNavigatorExternalInterface(CThing& obstacle);
    virtual bool IsMovementBlockedAt(const C3DVector&,const C3DVector&,bool&,bool&) const;
    virtual float GetTerrainDesirabilityAt(const C3DVector&) const;
    virtual float GetTerrainHeightAt(const C3DVector&) const;
    virtual float GetThemeHeightAt(const C3DVector&) const;
    virtual float FindPosZAt(const C3DVector&,bool) const;
    virtual float FindPosZAtIncludingThemes(const C3DVector&,bool) const;
    virtual float PeekNavigatorRadius(bool) const;
    virtual C2DVector PeekNavigatorOrientation() const;
    virtual C2DVector PeekNavigatorPosition2D() const;
    virtual C3DVector PeekNavigatorPosition3D() const;
    virtual float PeekNavigatorMaxSpeed(const C3DVector&) const;
    virtual const std::vector<CSteeringAgent const *,std::allocator<CSteeringAgent const *> >& GetNavigatorObstacles() const;
    virtual std::vector<CSteeringAgent const *,std::allocator<CSteeringAgent const *> >& GetNavigatorObstacles();
    virtual std::vector<CSteeringAgent const *,std::allocator<CSteeringAgent const *> >* GetPNavigatorObstacles();
    virtual const CSteeringAgent* GetPThingToNotAvoid() const;
    virtual float GetProximityForDirectApproach() const;
    virtual long GetNavigationLevelAt(const C3DVector&) const;
    virtual long GetConstantFPS() const;
    virtual float GetMinPathCost() const;
    virtual float GetMaxPathCost() const;
    virtual bool IsPlayer() const;
    virtual bool IsDead() const;
    virtual float GetForwardNavigationWidthExtension() const;
    virtual ~CObstacleNavigatorExternalInterface();
    virtual CNavigatorExternalInterface* Clone() const;
private:
    CThing* Obstacle;                                                        // +0x04
    std::vector<CSteeringAgent const *,std::allocator<CSteeringAgent const *> > DummyAgentList;   // +0x08
};
FABLE_STATIC_ASSERT_AT(41,sizeof(CObstacleNavigatorExternalInterface)==0x14);
#endif
