// Behaviour test for 0x00B9AB30: CEnginePrimitiveManagerRepeatedStaticMeshes::AddRepeatedStaticMesh(desc) -- makes a repeated static mesh primitive, fills it from the description and adds it to the scene
// It links the row's own object. Expected from the code of Fable.exe: new of B0 bytes, the base constructor with type 2A and mask 8, zeros and the class table; a handle to it; UpdateRepeatedStaticMesh; the bit for "not persistent"; AddPrimitive with 1 on the second scene; the result is a counted copy of the handle, then the first handle goes.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[256];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void* __fastcall Function(void* manager, void* edx, void** result, void* desc);
#pragma comment(linker, "/alternatename:@Function@16=?AddRepeatedStaticMesh@CEnginePrimitiveManagerRepeatedStaticMeshes@@QAE?AVCEnginePrimitiveHandle@@ABUCAddMeshDesc@NEnginePrimitiveManagerRepeatedStaticMeshes@@@Z")
extern "C" void* PrimitiveTable[]; extern "C" void* HandleTable[];
#pragma comment(linker, "/alternatename:_PrimitiveTable=??_7CEngineInternalPrimitiveRepeatedStaticMesh@@6B@")
#pragma comment(linker, "/alternatename:_HandleTable=??_7CEnginePrimitiveHandle@@6B@")
static char g_primitive[0xB0], g_desc[0x68], g_scene[4], g_manager[0x20], g_before; static void* g_handle; static long g_count;
void* __cdecl operator new(unsigned int size) { Log("new"); CHECK(size == 0xB0); return g_primitive; }
void __cdecl operator delete(void*) { CHECK(false); }
extern "C" void* __fastcall BaseCreated(void* object, void*, long type, unsigned long mask) { Log("base+"); CHECK(object == g_primitive && type == 0x2A && mask == 8); return object; }
extern "C" void __fastcall HandleCreated(void* handle) { Log("handle+"); g_handle = handle; }
extern "C" void __fastcall HandleDestroyed(void* handle) { Log("handle-"); CHECK(handle == g_handle); }
static void __fastcall Wrong(void*) { CHECK(false); }
static void __fastcall Delete(void* object) { Log("delete"); CHECK(object == g_primitive && At<long>(object, 4) == 0); }
static void __fastcall NotifyReleased(void* object, void*, void* handle) { Log("notify"); CHECK(object == g_primitive && handle == g_handle && At<long>(object, 4) == 1); }
static void* g_table[] = { (void*)Wrong, (void*)Delete, (void*)Wrong, (void*)NotifyReleased, (void*)Wrong };
extern "C" void __fastcall Update(void* manager, void*, void** handle, void* desc)
{
    Log("update"); CHECK(manager == g_manager && handle == g_handle && handle[0] == (void*)HandleTable && handle[1] == g_primitive && desc == g_desc); CHECK(At<void*>(g_primitive, 0) == (void*)PrimitiveTable);
    for (int i = 4; i < 0xB0; ++i) CHECK(g_primitive[i] == ((i >= 0x48 && i < 0x50) || (i >= 0x70 && i < 0x80) ? 0 : (char)0xAB));
    At<void*>(g_primitive, 0) = g_table; At<long>(g_primitive, 4) = g_count; g_primitive[0x34] = g_before;       // from here on a table and a count of the test
}
extern "C" void __fastcall AddPrimitive(void* scene, void*, void* primitive, unsigned long layers) { Log("add"); CHECK(scene == g_scene && primitive == g_primitive && layers == 1); CHECK(g_primitive[0x34] == (char)((g_before & ~2) | (g_desc[0x58] ? 0 : 2))); }
#pragma comment(linker, "/alternatename:??0CEngineInternalPrimitiveBase@@QAE@JK@Z=@BaseCreated@16")
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=@HandleCreated@4")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@HandleDestroyed@4")
#pragma comment(linker, "/alternatename:?UpdateRepeatedStaticMesh@CEnginePrimitiveManagerRepeatedStaticMeshes@@QAEXABVCEnginePrimitiveHandle@@ABUCAddMeshDesc@NEnginePrimitiveManagerRepeatedStaticMeshes@@@Z=@Update@16")
#pragma comment(linker, "/alternatename:?AddPrimitive@CEngineScene@@QAEXAAVCEngineInternalPrimitiveBase@@K@Z=@AddPrimitive@16")
extern "C" void __cdecl Unused() { CHECK(false); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??1CEngineInternalPrimitiveOcclusionBase@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:?AddChildPrimitive@CEngineInternalPrimitiveBase@@UAEKABVCEnginePrimitive@@K@Z=_Unused")
#pragma comment(linker, "/alternatename:?ClearAllChildPrimitives@CEngineInternalPrimitiveBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ClearChildPrimitive@CEngineInternalPrimitiveBase@@UAEXK@Z=_Unused")
#pragma comment(linker, "/alternatename:?CollectStats@CEngineInternalPrimitiveBase@@UBEXAAV?$map@KKU?$less@K@std@@V?$allocator@U?$pair@$$CBKK@std@@@2@@std@@W4EEnginePrimitiveStatIndex@@K@Z=_Unused")
#pragma comment(linker, "/alternatename:?CollectStats@CEngineInternalPrimitiveRepeatedStaticMesh@@UBEXAAV?$map@KKU?$less@K@std@@V?$allocator@U?$pair@$$CBKK@std@@@2@@std@@W4EEnginePrimitiveStatIndex@@K@Z=_Unused")
#pragma comment(linker, "/alternatename:?Delete@CIVCountedPointeeBase@@UBEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetAsOcclusionPrimitive@CEngineInternalPrimitiveOcclusionBase@@UAEPAV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetBoundingBoxTransform@CEngineInternalPrimitiveBase@@UAE_NAAVCMatrix3x4@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetBoundingBoxTransform@CEngineInternalPrimitiveRepeatedStaticMesh@@UAE_NAAVCMatrix3x4@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetBoundingBoxWorldSpace@CEngineInternalPrimitiveBase@@UAE_NAAVC3DBoundingBox@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetBoundingBoxWorldSpace@CEngineInternalPrimitiveRepeatedStaticMesh@@UAE_NAAVC3DBoundingBox@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetBoundingSphereRadiusWorldSpace@CEngineInternalPrimitiveBase@@UAE_NAAM@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetBoundingSphereWorldSpace@CEngineInternalPrimitiveBase@@UAE_NAAVC3DBoundingSphere@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetChildPrimitive@CEngineInternalPrimitiveBase@@UAEPAVCEnginePersistentPrimitiveBase@@K@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetChildPrimitiveHandle@CEngineInternalPrimitiveBase@@UAEXKAAVCEnginePrimitiveHandle@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetFadeDistance@CEngineInternalPrimitiveBase@@UBE?AVCEngineFadeDistance@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetFadeDistance@CEngineInternalPrimitiveRepeatedStaticMesh@@UBE?AVCEngineFadeDistance@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetMeshEffect@CEngineInternalPrimitiveBase@@UBE_NAAV?$CIVCountedPointer@VCEngineMeshEffect@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetObjectTransform@CEngineInternalPrimitiveBase@@UBE_NAAVCMatrix3x4@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetWorldPosition@CEngineInternalPrimitiveBase@@UAE_NAAVC3DVector@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsInsideFrustum@CEngineInternalPrimitiveBase@@UAE_NABVCEngineCamera@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsInsideFrustum@CEngineInternalPrimitiveRepeatedStaticMesh@@UAE_NABVCEngineCamera@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?NotifyReleased@CEngineInternalPrimitiveBase@@MAEXABVCEnginePrimitiveHandle@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?PostRender@CEngineInternalPrimitiveBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ResetOcclusionInfo@CEngineInternalPrimitiveOcclusionBase@@UAEXW4EEngineOcclusionLayer@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetAnimation@CEngineInternalPrimitiveBase@@UAEXABVCEnginePrimitiveAnimation@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetChildPrimitive@CEngineInternalPrimitiveBase@@UAEXKAAVCEnginePrimitiveHandle@@ABVCEnginePrimitive@@K@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetChildPrimitive@CEngineInternalPrimitiveBase@@UAEXKABVCEnginePrimitive@@K@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetMeshEffect@CEngineInternalPrimitiveBase@@UAEXABV?$CIVCountedPointer@VCEngineMeshEffect@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetObjectTransform@CEngineInternalPrimitiveBase@@UAE_NABVCMatrix3x4@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetPosition@CEngineInternalPrimitiveBase@@UAEXABVCEnginePrimitivePosition@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Update@CEngineInternalPrimitiveBase@@UAEXABVCEnginePrimitive@@K@Z=_Unused")
#pragma comment(linker, "/alternatename:?WasRendered@CEngineInternalPrimitiveBase@@MBE_NXZ=_Unused")
int main()
{
    static void* scenes[3] = { 0, g_scene, 0 }; static void* list[1] = { scenes };
    for (int count = 0; count < 3; ++count) for (int persistent = 0; persistent < 2; ++persistent) for (int bits = 0; bits < 2; ++bits) {
        memset(g_primitive, 0xAB, sizeof g_primitive); memset(g_desc, 0xAB, sizeof g_desc); g_desc[0x58] = (char)persistent; g_before = bits ? (char)0xFF : 0; g_count = count; At<void*>(g_manager, 4) = list;
        void* result[3] = { 0, 0, g_scene }; CHECK(Function(g_manager, 0, result, g_desc) == result);
        EXPECT(count ? "new base+ handle+ update add handle- " : "new base+ handle+ update add notify delete handle- ");      // the last one only when the update left no reference
        CHECK(result[0] == (void*)HandleTable && result[1] == g_primitive && result[2] == g_scene); CHECK(At<long>(g_primitive, 4) == count);
    }
    printf(g_fails ? "00b9ab30_TEST FAIL\n" : "00b9ab30_TEST PASS\n");
    return g_fails ? 1 : 0;
}
