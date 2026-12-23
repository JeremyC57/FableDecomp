#include <stdio.h>

class CMatrix3x4 { public: float m[12]; };

class CEngineInternalPrimitive2DStaticMesh { public:
    virtual bool GetTransformFrameStart(CMatrix3x4& out) const;      // 0x00B9D0B0
    char pad[0x70 - 4];                                               // after the table pointer
    CMatrix3x4 frame;                                                 // +0x70
};

int main()
{
    static unsigned long raw[sizeof(CEngineInternalPrimitive2DStaticMesh) / 4];                         // no constructor and no table: the function is called directly
    CEngineInternalPrimitive2DStaticMesh& obj = *(CEngineInternalPrimitive2DStaticMesh*)raw;
    for (int i = 0; i < 12; ++i) obj.frame.m[i] = (float)(i * 3 + 1);
    CMatrix3x4 dst;
    for (int i = 0; i < 12; ++i) dst.m[i] = -1.0f;
    bool r = obj.CEngineInternalPrimitive2DStaticMesh::GetTransformFrameStart(dst);
    bool ok = r;
    for (int i = 0; i < 12; ++i) if (dst.m[i] != (float)(i * 3 + 1)) ok = false;
    if (ok) printf("00b9d0b0_TEST PASS\n");
    else printf("FAIL\n");
    return 0;
}