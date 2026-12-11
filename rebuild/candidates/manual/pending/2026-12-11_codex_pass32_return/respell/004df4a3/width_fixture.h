static std::vector<const CSteeringAgent*> unusedAgents;
// The fixture calls only the width slot. Any other virtual call is a test failure.
bool NavClass::IsMovementBlockedAt(const C3DVector&,const C3DVector&,bool&,bool&) const { assert(false); return 0; }
float NavClass::GetTerrainDesirabilityAt(const C3DVector&) const { assert(false); return 0; }
float NavClass::GetTerrainHeightAt(const C3DVector&) const { assert(false); return 0; }
float NavClass::GetThemeHeightAt(const C3DVector&) const { assert(false); return 0; }
float NavClass::FindPosZAt(const C3DVector&,bool) const { assert(false); return 0; }
float NavClass::FindPosZAtIncludingThemes(const C3DVector&,bool) const { assert(false); return 0; }
float NavClass::PeekNavigatorRadius(bool) const { assert(false); return 0; }
C2DVector NavClass::PeekNavigatorOrientation() const { assert(false); return C2DVector(); }
C2DVector NavClass::PeekNavigatorPosition2D() const { assert(false); return C2DVector(); }
C3DVector NavClass::PeekNavigatorPosition3D() const { assert(false); return C3DVector(); }
float NavClass::PeekNavigatorMaxSpeed(const C3DVector&) const { assert(false); return 0; }
const std::vector<CSteeringAgent const *,std::allocator<CSteeringAgent const *> >& NavClass::GetNavigatorObstacles() const { assert(false); return unusedAgents; }
std::vector<CSteeringAgent const *,std::allocator<CSteeringAgent const *> >& NavClass::GetNavigatorObstacles() { assert(false); return unusedAgents; }
std::vector<CSteeringAgent const *,std::allocator<CSteeringAgent const *> >* NavClass::GetPNavigatorObstacles() { assert(false); return 0; }
const CSteeringAgent* NavClass::GetPThingToNotAvoid() const { assert(false); return 0; }
float NavClass::GetProximityForDirectApproach() const { assert(false); return 0; }
long NavClass::GetNavigationLevelAt(const C3DVector&) const { assert(false); return 0; }
long NavClass::GetConstantFPS() const { assert(false); return 0; }
float NavClass::GetMinPathCost() const { assert(false); return 0; }
float NavClass::GetMaxPathCost() const { assert(false); return 0; }
bool NavClass::IsPlayer() const { assert(false); return 0; }
bool NavClass::IsDead() const { assert(false); return 0; }
CNavigatorExternalInterface* NavClass::Clone() const { assert(false); return 0; }

