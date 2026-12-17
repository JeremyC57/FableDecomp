// CObstacleNavigatorExternalInterface::GetProximityForDirectApproach @ 0x004DF485
// Leaf: ?GetProximityForDirectApproach@CObstacleNavigatorExternalInterface@@UBEMXZ
// P5C_RD_1 (PLAN5 ruling 2): 0x0128F608 / 0x0122DEDC / 0x01238E00 are the compiler literals __real@40c90fdb / __real@00000000 / __real@3b360b61.
// Disassembly:
//   fld dword ptr ds:[0x122dedc]
//   ret
// Reads a global float and returns it (float return via ST(0)).

class CObstacleNavigatorExternalInterface { public: virtual float GetProximityForDirectApproach() const; };
float CObstacleNavigatorExternalInterface::GetProximityForDirectApproach() const
{
    return 0.0f;
}
// Flatten route (flatten_pilot v4, NF324): CObstacleNavigatorExternalInterface_GetProximityForDirectApproach -> CObstacleNavigatorExternalInterface::GetProximityForDirectApproach, the RTTI-placed PDB member; class model: the row's local class model.
