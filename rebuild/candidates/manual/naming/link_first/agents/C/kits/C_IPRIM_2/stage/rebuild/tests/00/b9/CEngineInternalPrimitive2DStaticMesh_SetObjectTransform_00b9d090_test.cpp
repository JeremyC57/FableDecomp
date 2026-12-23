#include <stdio.h>

class CMatrix3x4 { public: float m[12]; };

class CEngineInternalPrimitive2DStaticMesh { public:
    virtual bool SetObjectTransform(const CMatrix3x4& m);             // 0x00B9D090
    char pad[0x70 - 4];                                               // after the table pointer
    CMatrix3x4 transform;                                             // +0x70
};

int main() {
    static unsigned long raw[sizeof(CEngineInternalPrimitive2DStaticMesh) / 4];                         // zeroed; no constructor and no table: the function is called directly
    CEngineInternalPrimitive2DStaticMesh& obj = *(CEngineInternalPrimitive2DStaticMesh*)raw;
    CMatrix3x4 src;
    for (int i = 0; i < 12; ++i) src.m[i] = (float)(i + 1) * 1.5f;

    bool r = obj.CEngineInternalPrimitive2DStaticMesh::SetObjectTransform(src);

    bool ok = r;
    for (int i = 0; i < 12; ++i)
        if (obj.transform.m[i] != src.m[i]) ok = false;

    if (ok) printf("00b9d090_TEST PASS\n");
    else printf("FAIL\n");
    return 0;
}