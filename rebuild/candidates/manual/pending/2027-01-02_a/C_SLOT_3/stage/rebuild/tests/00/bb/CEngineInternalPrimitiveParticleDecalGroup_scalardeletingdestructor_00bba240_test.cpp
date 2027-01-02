// Behaviour test for 0x00BBA240 CEngineInternalPrimitiveParticleDecalGroup::`scalar deleting destructor'(unsigned int flags). It runs the row's own object.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#pragma comment(linker, "/alternatename:@target@12=??_GCEngineInternalPrimitiveParticleDecalGroup@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:_own_table=??_7CEngineInternalPrimitiveParticleDecalGroup@@6B@")
#pragma comment(linker, "/alternatename:_root_table=??_7CIVCountedPointeeBase@@6B@")
#pragma comment(linker, "/alternatename:_own_delete=??_GCEngineInternalPrimitiveParticleDecalGroup@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:??1?$_List_base@JV?$allocator@J@std@@@std@@QAE@XZ=@dtor_l@4")
#pragma comment(linker, "/alternatename:?clear@?$_List_base@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@QAEXXZ=@clear_h@4")
// Every other function the object names must not be called.
extern "C" void not_called() { std::printf("unexpected call\n"); std::exit(9); }
#pragma comment(linker, "/alternatename:??0CEngineInternalPrimitiveBase@@QAE@JK@Z=_not_called")
#pragma comment(linker, "/alternatename:??_ECEngineInternalPrimitiveParticleDecal@@UAEPAXI@Z=_not_called")
#pragma comment(linker, "/alternatename:??_ECEngineInternalPrimitiveParticleDecalGroup@@UAEPAXI@Z=_not_called")
#pragma comment(linker, "/alternatename:??_ECEngineInternalPrimitiveParticleGroup@@UAEPAXI@Z=_not_called")
#pragma comment(linker, "/alternatename:??_ECIVCountedPointeeBase@@UAEPAXI@Z=_not_called")
#pragma comment(linker, "/alternatename:?AddChildPrimitive@CEngineInternalPrimitiveBase@@UAEKABVCEnginePrimitive@@K@Z=_not_called")
#pragma comment(linker, "/alternatename:?AddChildPrimitive@CEngineInternalPrimitiveParticleGroup@@UAEKABVCEnginePrimitive@@K@Z=_not_called")
#pragma comment(linker, "/alternatename:?ClearAllChildPrimitives@CEngineInternalPrimitiveBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?ClearAllChildPrimitives@CEngineInternalPrimitiveParticleGroup@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?ClearChildPrimitive@CEngineInternalPrimitiveBase@@UAEXK@Z=_not_called")
#pragma comment(linker, "/alternatename:?ClearChildPrimitive@CEngineInternalPrimitiveParticleGroup@@UAEXK@Z=_not_called")
#pragma comment(linker, "/alternatename:?CollectStats@CEngineInternalPrimitiveBase@@UBEXAAV?$map@KKU?$less@K@std@@V?$allocator@U?$pair@$$CBKK@std@@@2@@std@@W4EEnginePrimitiveStatIndex@@K@Z=_not_called")
#pragma comment(linker, "/alternatename:?Delete@CIVCountedPointeeBase@@UBEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?GetAsOcclusionPrimitive@CEngineInternalPrimitiveBase@@UAEPAVCEngineInternalPrimitiveOcclusionBase@@XZ=_not_called")
#pragma comment(linker, "/alternatename:?GetBoundingBoxTransform@CEngineInternalPrimitiveBase@@UAE_NAAVCMatrix3x4@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?GetBoundingBoxWorldSpace@CEngineInternalPrimitiveBase@@UAE_NAAVC3DBoundingBox@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?GetBoundingSphereRadiusWorldSpace@CEngineInternalPrimitiveBase@@UAE_NAAM@Z=_not_called")
#pragma comment(linker, "/alternatename:?GetBoundingSphereWorldSpace@CEngineInternalPrimitiveBase@@UAE_NAAVC3DBoundingSphere@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?GetBoundingSphereWorldSpace@CEngineInternalPrimitiveParticleGroup@@UAE_NAAVC3DBoundingSphere@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?GetChildPrimitive@CEngineInternalPrimitiveBase@@UAEPAVCEnginePersistentPrimitiveBase@@K@Z=_not_called")
#pragma comment(linker, "/alternatename:?GetChildPrimitive@CEngineInternalPrimitiveParticleGroup@@UAEPAVCEnginePersistentPrimitiveBase@@K@Z=_not_called")
#pragma comment(linker, "/alternatename:?GetChildPrimitiveHandle@CEngineInternalPrimitiveBase@@UAEXKAAVCEnginePrimitiveHandle@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?GetChildPrimitiveHandle@CEngineInternalPrimitiveParticleGroup@@UAEXKAAVCEnginePrimitiveHandle@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?GetFadeDistance@CEngineInternalPrimitiveBase@@UBE?AVCEngineFadeDistance@@XZ=_not_called")
#pragma comment(linker, "/alternatename:?GetMeshEffect@CEngineInternalPrimitiveBase@@UBE_NAAV?$CIVCountedPointer@VCEngineMeshEffect@@@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?GetObjectTransform@CEngineInternalPrimitiveBase@@UBE_NAAVCMatrix3x4@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?GetRenderLayerMask@CEngineInternalPrimitiveParticleGroup@@UBEKXZ=_not_called")
#pragma comment(linker, "/alternatename:?GetWorldPosition@CEngineInternalPrimitiveParticleDecal@@UAE_NAAVC3DVector@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?GetWorldPosition@CEngineInternalPrimitiveParticleGroup@@UAE_NAAVC3DVector@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?IsInsideFrustum@CEngineInternalPrimitiveBase@@UAE_NABVCEngineCamera@@_N@Z=_not_called")
#pragma comment(linker, "/alternatename:?NotifyReleased@CEngineInternalPrimitiveBase@@MAEXABVCEnginePrimitiveHandle@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?PostRender@CEngineInternalPrimitiveBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?PrimTypeMatchesGroup@CEngineInternalPrimitiveParticleDecalGroup@@UAE_NJ@Z=_not_called")
#pragma comment(linker, "/alternatename:?PrimTypeMatchesGroup@CEngineInternalPrimitiveParticleGroup@@UAE_NJ@Z=_not_called")
#pragma comment(linker, "/alternatename:?SetAnimation@CEngineInternalPrimitiveBase@@UAEXABVCEnginePrimitiveAnimation@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?SetChildPrimitive@CEngineInternalPrimitiveBase@@UAEXKAAVCEnginePrimitiveHandle@@ABVCEnginePrimitive@@K@Z=_not_called")
#pragma comment(linker, "/alternatename:?SetChildPrimitive@CEngineInternalPrimitiveBase@@UAEXKABVCEnginePrimitive@@K@Z=_not_called")
#pragma comment(linker, "/alternatename:?SetChildPrimitive@CEngineInternalPrimitiveParticleGroup@@UAEXKAAVCEnginePrimitiveHandle@@ABVCEnginePrimitive@@K@Z=_not_called")
#pragma comment(linker, "/alternatename:?SetChildPrimitive@CEngineInternalPrimitiveParticleGroup@@UAEXKABVCEnginePrimitive@@K@Z=_not_called")
#pragma comment(linker, "/alternatename:?SetMeshEffect@CEngineInternalPrimitiveBase@@UAEXABV?$CIVCountedPointer@VCEngineMeshEffect@@@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?SetObjectTransform@CEngineInternalPrimitiveBase@@UAE_NABVCMatrix3x4@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?SetPosition@CEngineInternalPrimitiveBase@@UAEXABVCEnginePrimitivePosition@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?Update@CEngineInternalPrimitiveParticleDecal@@UAEXABVCEnginePrimitive@@K@Z=_not_called")
#pragma comment(linker, "/alternatename:?Update@CEngineInternalPrimitiveParticleDecalGroup@@UAEXABVCEnginePrimitive@@K@Z=_not_called")
#pragma comment(linker, "/alternatename:?Update@CEngineInternalPrimitiveParticleGroup@@UAEXABVCEnginePrimitive@@K@Z=_not_called")
#pragma comment(linker, "/alternatename:?WasRendered@CEngineInternalPrimitiveBase@@MBE_NXZ=_not_called")
#pragma comment(linker, "/alternatename:_malloc=_not_called")
void* operator new(unsigned int) { not_called(); return 0; }
static struct Call { char who; void* self; } gCalls[8]; static int gN;
static void note(char who, void* self) { if (gN < 8) { gCalls[gN].who = who; gCalls[gN].self = self; } ++gN; }
extern "C" void __fastcall dtor_l(void* self) { note('l', self); }        // ~_List_base<long> 0x0042AB73
extern "C" void __fastcall clear_h(void* self) { note('c', self); }       // _List_base<CEnginePrimitiveHandle>::clear 0x00834F90
extern "C" void __cdecl free(void* p) { note('m', p); }
void operator delete(void* p) { note('f', p); }
extern "C" void* own_table[]; extern "C" void own_delete();          // the class table in the row's object, and its deleting destructor 0x00BBA240
extern "C" void* root_table[];                                         // the table of CIVCountedPointeeBase, 0x012354D0
extern "C" void* __fastcall target(void* self, int, unsigned int flags);
// The object's own ~CEngineInternalPrimitiveParticleGroup (equal to 0x00BBA140) runs: the id list +0x58, the array +0x4C, the handle list +0x48, the table of the root base.
int main()
{
    int ok = own_table[0] == (void*)own_delete;
    for (int i = 0; i < 16; ++i) {
        unsigned int obj[64], was[64]; static int array_, node_; const unsigned int flags = i & 3;
        std::memset(obj, 0x5A, sizeof obj); obj[0x4C / 4] = i & 4 ? (unsigned int)&array_ : 0; obj[0x48 / 4] = i & 8 ? (unsigned int)&node_ : 0;
        std::memcpy(was, obj, sizeof obj); was[0] = (unsigned int)root_table;
        gN = 0; void* r = target(obj, 0x1234, flags); int k = 0;
        ok &= gCalls[k].who == 'l' && gCalls[k].self == obj + 0x58 / 4; ++k;
        if (i & 4) { ok &= gCalls[k].who == 'm' && gCalls[k].self == &array_; ++k; }
        ok &= gCalls[k].who == 'c' && gCalls[k].self == obj + 0x48 / 4; ++k;
        if (i & 8) { ok &= gCalls[k].who == 'm' && gCalls[k].self == &node_; ++k; }
        if (flags & 1) { ok &= gCalls[k].who == 'f' && gCalls[k].self == obj; ++k; }
        ok &= r == obj && gN == k && std::memcmp(obj, was, sizeof obj) == 0;
    }
    std::printf(ok ? "CLandscapeBackgroundPatch_00bba240_TEST PASS\n" : "00bba240_TEST FAIL\n");
    return ok ? 0 : 1;
}
