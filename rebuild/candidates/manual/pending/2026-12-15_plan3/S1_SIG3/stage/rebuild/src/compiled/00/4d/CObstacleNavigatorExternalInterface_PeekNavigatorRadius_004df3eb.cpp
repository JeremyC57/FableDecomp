// Leaf: ?PeekNavigatorRadius@CObstacleNavigatorExternalInterface@@UBEM_N@Z
#pragma optimize("s",on)
struct CNavigatorRadiusHolder
{
    char pad0[0x34];
    float radius;
};

struct CObstacleNavigatorField4
{
    char pad0[0x60];
    CNavigatorRadiusHolder* holder;
};

class CObstacleNavigatorExternalInterface
{
public:
    // N3 S1_LV1: the RTTI slot self ?PeekNavigatorRadius@CObstacleNavigatorExternalInterface@@UBEM_N@Z (Ego_r + FableWin): virtual const
    // thiscall with one bool (ret 4); the vptr replaces the +0 word.
    virtual float PeekNavigatorRadius(bool bSomeFlag) const;

    CObstacleNavigatorField4* Obstacle;
};

float CObstacleNavigatorExternalInterface::PeekNavigatorRadius(bool bSomeFlag) const
{
    return Obstacle->holder->radius;
}