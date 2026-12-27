// 0x00B900A0 CEngineSceneEnumeratorResetVisibilityRatio::ProcessPrimitive, linked against the built function: changes neither the enumerator nor the primitive
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_VT_CENGINESCENEENUMERATORRESETVISIBILITYRATIO
#include "engine/CEngineSceneEnumeratorResetVisibilityRatio.h"
int main()
{
    unsigned char enumerator[sizeof(CEngineSceneEnumeratorResetVisibilityRatio)], primitive[256];
    memset(enumerator, 0x5A, sizeof(enumerator)); memset(primitive, 0xA5, sizeof(primitive));
    ((CEngineSceneEnumeratorResetVisibilityRatio*)enumerator)->CEngineSceneEnumeratorResetVisibilityRatio::ProcessPrimitive(*(CEngineInternalPrimitiveBase*)primitive);
    bool ok = true;
    for (unsigned i = 0; i < sizeof(enumerator); ++i) ok = ok && enumerator[i] == 0x5A;
    for (unsigned j = 0; j < sizeof(primitive); ++j) ok = ok && primitive[j] == 0xA5;
    printf("AUTO_TINY_00b900a0_TEST %s\n", ok ? "PASS" : "FAIL");
    return ok ? 0 : 1;
}
