// Behaviour test for 0x00B84030, linked against the unit of the cloth simulations and reached through its only caller in Fable.exe: the deleting destructor 0x00B841E0 in slot 0 of the table
// of CEngineClothSimulation2DAnimatedMesh. That function must call `??1CEngineClothSimulationAnimatedMesh@@UAE@XZ`; then the order is ClearParticleSims, the array destroyed and freed, the base destructor, and the
// object itself is not freed when bit 0 is not set. (0x00B81E60 and 0x00B84030 have the same bytes and the linker folds them in a test program, so each has a test through its own caller.)
#define FABLE_RETAIL_VT_CENGINECLOTHSIMULATIONSTATICMESH
#define FABLE_RETAIL_VT_CENGINECLOTHSIMULATIONANIMATEDMESH
#define FABLE_RETAIL_VT_CENGINECLOTHSIMULATION2DANIMATEDMESH
#define FABLE_RETAIL_CPARTICLECONTEXT_CTOR_BODY
#define FABLE_RETAIL_CENGINESIMULATIONBASE_CTOR
#define FABLE_RETAIL_CENGINESIMULATIONMANAGER_MEMBERS
#define FABLE_RETAIL_CENGINESIMULATIONMANAGER
#define FABLE_RETAIL_CENGINESIMULATIONMANAGER_GETNEXTSIMSTEPOFFSET
#define FABLE_RETAIL_CMATRIX3X4_SETIDENTITY
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVESTATICMESH
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEANIMATEDMESH
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_SIZE128
#include "engine/CEngineInternalPrimitiveStaticMesh.h"
#include "engine/CEngineInternalPrimitiveAnimatedMesh.h"
#include "engine/CEngineClothSimulationStaticMesh.h"
#include "engine/CEngineClothSimulation2DAnimatedMesh.h"
#include "engine/CEngineSimulationManager.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
extern "C" void Destructor();
#pragma comment(linker, "/alternatename:_Destructor=??1CEngineClothSimulationAnimatedMesh@@UAE@XZ")
namespace NEngineInternal { CEngineSimulationManager* GPSimulationManager; }
static char g_log[16]; static int g_n = 0;
static unsigned long g_info[4];   // the count block of one array element: RefCount, DeleteFunc, Data
static void Log(char c) { g_log[g_n++] = c; g_log[g_n] = 0; }
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { Log(g_info[0] == 1 ? 'B' : 'b'); }
void CEngineClothSimulationMeshBase::ClearParticleSims() { Log(g_info[0] == 2 ? 'C' : 'c'); }
extern "C" void NotCalled() { std::abort(); }   // the other slots of the class tables
#pragma comment(linker, "/alternatename:?CalcAndSetRunState@CEngineClothSimulation2DAnimatedMesh@@MAE_NXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?CalcAndSetRunState@CEngineClothSimulationAnimatedMesh@@MAE_NXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?CalcAndSetRunState@CEngineClothSimulationStaticMesh@@MAE_NXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?GetDeltaTransform@CEngineClothSimulationMeshBase@@UBEXAAVCMatrix3x4@@@Z=_NotCalled")
#pragma comment(linker, "/alternatename:?GetGravityVector@CEngineClothSimulationMeshBase@@UBE?AVC3DVector@@XZ=_NotCalled")
#pragma comment(linker, "/alternatename:?GetMaximumDistanceError@CEngineSimulationBase@@UBEMXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?GetMaximumIterations@CEngineSimulationBase@@UBEJXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?GetWindVector@CEngineClothSimulationMeshBase@@UBE?AVC3DVector@@XZ=_NotCalled")
#pragma comment(linker, "/alternatename:?IsRunning@CEngineClothSimulationMeshBase@@UBE_NXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?Render@CEngineClothSimulation2DAnimatedMesh@@UAEXABVC3DPrimitive2@@ABVCEngineSubPrimitiveAnimatedMesh@@ABVC3DMesh2@@ABVC3DAnimationBlendState@@3MABVCMatrix3x4@@W4ERenderPassType@@@Z=_NotCalled")
#pragma comment(linker, "/alternatename:?Render@CEngineClothSimulationAnimatedMesh@@UAEXABVC3DPrimitive2@@ABVCEngineSubPrimitiveAnimatedMesh@@ABVC3DMesh2@@ABVC3DAnimationBlendState@@3MABVCMatrix3x4@@W4ERenderPassType@@@Z=_NotCalled")
#pragma comment(linker, "/alternatename:?RunSimulation@CEngineClothSimulationAnimatedMesh@@UAEXXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?RunSimulation@CEngineClothSimulationStaticMesh@@UAEXXZ=_NotCalled")
typedef void* (__fastcall* TDelete)(void* self, int edx, unsigned int flags);
static const void* CallTarget(const void* code)   // the first E8 call of a deleting destructor
{
    const unsigned char* p = (const unsigned char*)code;
    if (*p == 0xE9) p += 5 + *(const long*)(p + 1);
    for (int i = 0; i < 12; ++i)
        if (p[i] == 0xE8) return p + i + 5 + *(const long*)(p + i + 1);
    return 0;
}
static bool Run(TDelete destroy, void* object)   // one element with two owners: afterwards it has one, and the order is ClearParticleSims, array, base
{
    unsigned long* block = (unsigned long*)std::malloc(8);
    block[0] = 1; block[1] = (unsigned long)g_info; g_info[0] = 2;
    unsigned long* array = (unsigned long*)object + 3;           // ParticleSims +0x0C
    array[0] = (unsigned long)block; array[1] = array[2] = (unsigned long)(block + 2);
    g_n = 0; g_log[0] = 0;
    return destroy(object, 0, 0) == object && std::strcmp(g_log, "CB") == 0;
}
int main()
{
    static unsigned long manager[64]; static unsigned long buf[256];
    NEngineInternal::GPSimulationManager = (CEngineSimulationManager*)manager;
    void* object = new (buf) CEngineClothSimulation2DAnimatedMesh(0, 0, 0);
    TDelete destroy = (*(TDelete**)object)[0];
    bool ok = CallTarget((const void*)destroy) == (const void*)&Destructor;
    ok = ok && Run(destroy, object);
    std::printf(ok ? "00b84030_TEST PASS\n" : "00b84030_TEST FAIL\n");
    return !ok;
}
