// Behaviour test for 0x00BD7110: CEnginePrimitiveManagerAnimatedMeshesBase::RenderSubPrimitive(sub-primitive, pass)
// A plain mesh; a simulated one without simulations, with none for its cloth, and with one: its slot 9 gets eight arguments, the time by the bullet-time flag or by the primitive's interpolation set.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self, void*, void* sub, long pass);
#pragma comment(linker, "/alternatename:@Function@16=?RenderSubPrimitive@CEnginePrimitiveManagerAnimatedMeshesBase@@UAEXAAVCEngineSubPrimitiveBase@@W4ERenderPassType@@@Z")
static char g_sub[0x24], g_parent[0x128], g_primitive[0x24], g_cloth[0x10]; static int g_manager, g_simulations, g_found; static void* g_pointer[2]; extern "C" { float g_info[28]; } static float g_time;
struct CSimulation { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void Render(void* primitive, void* sub, unsigned long renderInfo, const void* start, const void* end, float time, void* block, long pass) { CHECK(this == TheSimulation() && primitive == g_primitive && sub == g_sub && renderInfo == 0xABCD && start == g_parent + 0x74 && end == g_parent + 0x7c && time == g_time && block == g_parent + 0xec && pass == 3); Log("simulated"); }
    static CSimulation* TheSimulation(); };
void CSimulation::v0() { CHECK(0); } void CSimulation::v1() { CHECK(0); } void CSimulation::v2() { CHECK(0); } void CSimulation::v3() { CHECK(0); } void CSimulation::v4() { CHECK(0); } void CSimulation::v5() { CHECK(0); } void CSimulation::v6() { CHECK(0); } void CSimulation::v7() { CHECK(0); } void CSimulation::v8() { CHECK(0); }
static CSimulation g_simulation; CSimulation* CSimulation::TheSimulation() { return &g_simulation; }
extern "C" void* __fastcall Find(void* self, void*, unsigned long index) { CHECK(self == &g_simulations && index == 0x77); Log("find"); return g_found ? &g_simulation : 0; }
extern "C" void __fastcall Mesh(void* self, void*, void* sub, long pass) { CHECK(self == &g_manager && sub == g_sub && pass == 3); Log("mesh"); }
#pragma comment(linker, "/alternatename:?FindSimulation@CEnginePrimitiveSimulationInfo@@QAEPAVCEngineSimulationBase@@K@Z=@Find@12")
#pragma comment(linker, "/alternatename:?RenderMeshPrimitive@CEnginePrimitiveManagerAnimatedMeshesBase@@QAEXAAVCEngineSubPrimitiveAnimatedMesh@@W4ERenderPassType@@@Z=@Mesh@16")
#pragma comment(linker, "/alternatename:?CurrentInterpolationInfo@CEngineInternalPrimitiveBase@@0VCEngineInterpolationInfo@@A=_g_info")
int main()
{
    int i; for (i = 0; i < 28; ++i) g_info[i] = 100.0f + i;
    At<void*>(g_sub, 0xc) = g_parent; At<void*>(g_sub, 0x18) = g_primitive; At<void*>(g_primitive, 0x20) = g_pointer; g_pointer[0] = g_cloth; At<long>(g_cloth, 0xc) = 0x77; At<long>(g_parent, 0xe4) = 0xABCD;
    At<long>(g_sub, 0x20) = 0x5A5A5A00; Function(&g_manager, 0, g_sub, 3); EXPECT("mesh ");
    g_sub[0x20] = 1; Function(&g_manager, 0, g_sub, 3); EXPECT("");
    At<void*>(g_parent, 0x64) = &g_simulations; Function(&g_manager, 0, g_sub, 3); EXPECT("find ");
    g_found = 1; for (i = 0; i < 3; ++i) { At<long>(g_parent, 0x2c) = i; g_time = 100.0f + 21 + 3 * i; Function(&g_manager, 0, g_sub, 3); EXPECT("find simulated "); }
    g_parent[0x60] = 1; g_time = 100.0f + 14; Function(&g_manager, 0, g_sub, 3); EXPECT("find simulated ");
    printf(g_fails ? "00bd7110_TEST FAIL\n" : "00bd7110_TEST PASS\n");
    return g_fails ? 1 : 0;
}
