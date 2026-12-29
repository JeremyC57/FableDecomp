// CObstacleNavigatorExternalInterface::GetMaxPathCost @ 0x004DF499
// Leaf: ?GetMaxPathCost@CObstacleNavigatorExternalInterface@@UBEMXZ
// P5C_RD_1 (PLAN5 ruling 2): 0x0128F608 / 0x0122DEDC / 0x01238E00 are the compiler literals __real@40c90fdb / __real@00000000 / __real@3b360b61.
// Disassembly:
//   fld dword ptr ds:[0x122dedc]
//   ret
// Reads a global float and returns it (float return via ST(0)).

// Size mode: 0x004DF499 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
class CObstacleNavigatorExternalInterface { public: virtual float GetMaxPathCost() const; };
float CObstacleNavigatorExternalInterface::GetMaxPathCost() const
{
    return 0.0f;
}
// Flatten route (flatten_pilot v4, NF324): CObstacleNavigatorExternalInterface_GetMaxPathCost -> CObstacleNavigatorExternalInterface::GetMaxPathCost, the RTTI-placed PDB member; class model: the row's local class model.
