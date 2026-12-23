// 00b8d0b0 behaviour test: CEngineOcclusionManager::GetResult answers 0 for every handle, with and without waiting
#include <stdio.h>
#include "../src/compiled/00/b8/CEngineInternalPrimitiveBase_AddChildPrimitive_00b8d0b0.cpp"
static CEngineOcclusionManager manager;
int main()
{
    if (manager.GetResult(0, true) != 0) { printf("FAIL handle 0\n"); return 1; }
    if (manager.GetResult(0x1234, false) != 0) { printf("FAIL handle 0x1234\n"); return 1; }
    if (manager.GetResult(0xffffffff, true) != 0) { printf("FAIL no handle\n"); return 1; }
    printf("OK_00b8d0b0\n");
    return 0;
}
