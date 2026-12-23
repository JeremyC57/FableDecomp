#include <stdio.h>

class C3DBoundingBox { public: float mn[3]; float mx[3]; };

class CEngineSceneGrid { public:
    int tag;
    bool GetCellBoundingBox(C3DBoundingBox& bbox, unsigned long x, unsigned long y);   // 0x00B92D10
};

static CEngineSceneGrid* g_self;
static C3DBoundingBox* g_bbox;
static unsigned long g_f58, g_f5c;

bool CEngineSceneGrid::GetCellBoundingBox(C3DBoundingBox& bbox, unsigned long f58, unsigned long f5c)
{
    g_self = this;
    g_bbox = &bbox;
    g_f58 = f58;
    g_f5c = f5c;
    return true;
}


class CEngineInternalPrimitiveOcclusionGroup { public:
    virtual bool GetBoundingBoxWorldSpace(C3DBoundingBox& bbox);      // 0x00BACBA0
    char pad[0x54 - 4];                                               // after the table pointer
    CEngineSceneGrid* Grid;                                           // +0x54
    unsigned long GridX;                                              // +0x58
    unsigned long GridY;                                              // +0x5c
};

int main()
{
    static unsigned long raw[sizeof(CEngineInternalPrimitiveOcclusionGroup) / 4];                         // no constructor and no table: the function is called directly
    CEngineInternalPrimitiveOcclusionGroup& obj = *(CEngineInternalPrimitiveOcclusionGroup*)raw;
    CEngineSceneGrid inner; inner.tag = 0x1234;
    obj.Grid = &inner;
    obj.GridX = 0x58585858;
    obj.GridY = 0x5c5c5c5c;
    C3DBoundingBox bb;

    bool r = obj.CEngineInternalPrimitiveOcclusionGroup::GetBoundingBoxWorldSpace(bb);

    if (r && g_self == &inner && g_bbox == &bb && g_f58 == 0x58585858 && g_f5c == 0x5c5c5c5c)
        printf("00bacba0_TEST PASS\n");
    else
        printf("FAIL r=%d self=%p bbox=%p f58=%x f5c=%x\n", r, g_self, g_bbox, g_f58, g_f5c);
    return 0;
}