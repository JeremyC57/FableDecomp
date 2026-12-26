// Behaviour test for 0x004DF46E CObstacleNavigatorExternalInterface::PeekNavigatorMaxSpeed: returns 0.0f (retail's pooled __real@00000000, 0x0122DEDC), ret 4.
// NF418 (2026-11-25): linked behaviour test: the row function is declared here, not defined, so the test links the row object (and
// defines its callees under the row's spellings); it asserts the value of the float literal the row now spells (a mutated literal fails).
#include <cstdio>
class C3DVector { public: float X, Y, Z; };
class CObstacleNavigatorExternalInterface {
public:
    virtual float PeekNavigatorMaxSpeed(const C3DVector& pos) const;
};
int main()
{
    CObstacleNavigatorExternalInterface navigator;
    C3DVector pos = { 1.0f, 2.0f, 3.0f };
    C3DVector origin = { 0.0f, 0.0f, 0.0f };
    float r = navigator.PeekNavigatorMaxSpeed(pos);
    float r2 = navigator.PeekNavigatorMaxSpeed(origin);
    if (r != 0.0f || r2 != 0.0f) { std::printf("BAD %f %f\n", r, r2); return 1; }
    std::printf("PASS_004df46e\n");
    return 0;
}
