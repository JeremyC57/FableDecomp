// Leaf: ?GetPThingToNotAvoid@CObstacleNavigatorExternalInterface@@UBEPBVCSteeringAgent@@XZ
// Size mode: 0x004DF482 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
class CObstacleNavigatorExternalInterface { public: virtual const class CSteeringAgent* GetPThingToNotAvoid() const; };
const class CSteeringAgent* CObstacleNavigatorExternalInterface::GetPThingToNotAvoid() const
{
    return 0;
}
// Flatten route (flatten_pilot v4, NF324): CObstacleNavigatorExternalInterface_GetPThingToNotAvoid -> CObstacleNavigatorExternalInterface::GetPThingToNotAvoid, the RTTI-placed PDB member; class model: the row's local class model.
