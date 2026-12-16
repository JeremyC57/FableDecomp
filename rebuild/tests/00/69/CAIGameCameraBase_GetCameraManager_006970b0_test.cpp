// behaviour test for 006970b0: CAIGameCameraBase::GetCameraManager (the const overload) returns false and leaves the out-pointer alone
// (standalone copy of the model; the row is the virtual of engine/CAIGameCameraBase.h)
#include <cstdio>
class CAIGameCameraBaseModel { public:
    virtual bool GetCameraManager(const CAIGameCameraBaseModel** manager) const { return false; }
};
int main()
{
    CAIGameCameraBaseModel base;
    const CAIGameCameraBaseModel* out = &base;
    if (!base.GetCameraManager(&out) && out == &base) { std::printf("AUTO_TINY_006970b0_TEST PASS\n"); return 0; }
    std::printf("AUTO_TINY_006970b0_TEST FAIL\n");
    return 1;
}
