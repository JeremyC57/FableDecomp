// Leaf: ?GetTerrainDesirabilityAt@CObstacleNavigatorExternalInterface@@UBEMABVC3DVector@@@Z
// CObstacleNavigatorExternalInterface::GetTerrainDesirabilityAt @ 0x004df3cb
// Retail:
//   fld dword ptr ds:[0x122ded8]   ; return global float
//   ret 4                          ; __fastcall: this in ecx, one 4-byte stack arg
//
// The function ignores 'this' and its single argument and just returns a
// global float value. Model it as a __fastcall member with one 4-byte
// parameter so the compiler emits 'ret 4'.


// Naming (N3 S1_LV1): the RTTI slot self ?GetTerrainDesirabilityAt@CObstacleNavigatorExternalInterface@@UBEMABVC3DVector@@@Z (Ego_r + FableWin): virtual const.
// Size mode: 0x004DF3CB is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
class C3DVector;
class CObstacleNavigatorExternalInterface { public:
    virtual float GetTerrainDesirabilityAt(const C3DVector& pos) const;
};

float CObstacleNavigatorExternalInterface::GetTerrainDesirabilityAt(const C3DVector& pos) const
{
    (void)&pos;
    return 1.0f;
}