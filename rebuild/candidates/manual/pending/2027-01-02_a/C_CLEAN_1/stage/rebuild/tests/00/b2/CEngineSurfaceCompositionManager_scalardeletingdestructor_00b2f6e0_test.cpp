// Behaviour test of 0x00B2F6E0, the scalar deleting destructor of CEngineSurfaceCompositionManager, run on the object of 0x00B2CB40, which writes it together with the class table.
// The destructor and operator delete are stand-ins. The function calls the destructor once with its object, then frees the object only if bit 0 of the flag is set, and returns the object.
#include <stdio.h>
#include <stdlib.h>
static int g_step, g_ended, g_freed; static void* g_endedWhat; static void* g_freedWhat;
void __cdecl operator delete(void* p) { g_freed = ++g_step; g_freedWhat = p; }
extern "C" void __fastcall EndObject(void* self) { g_ended = ++g_step; g_endedWhat = self; }
extern "C" void* __fastcall Subject(void* self, unsigned long, unsigned int flags);
int main()
{
    static const unsigned int flags[] = { 0, 1, 2, 3, 0xfffffffe, 0xffffffff, 0x100, 0x101 }; static char object[64]; int fails = 0;
    for (int i = 0; i < 8; ++i) {
        for (int k = 0; k < 64; ++k) object[k] = (char)(k + 1);
        g_step = g_ended = g_freed = 0; g_endedWhat = g_freedWhat = 0; void* self = object + 16;
        if (Subject(self, 0, flags[i]) != self) { ++fails; printf("flags %x: another result\n", flags[i]); }
        if (g_ended != 1 || g_endedWhat != self) { ++fails; printf("flags %x: the destructor is not the first call, or has another object\n", flags[i]); }
        if (flags[i] & 1 ? g_freed != 2 || g_freedWhat != self || g_step != 2 : g_step != 1) { ++fails; printf("flags %x: freed %d, %d calls\n", flags[i], g_freed, g_step); }
        for (int k = 0; k < 64; ++k) if (object[k] != (char)(k + 1)) { ++fails; printf("flags %x: byte %d is written\n", flags[i], k); break; }
    }
    printf(fails ? "FAIL\n" : "PASS_00b2f6e0\n"); return fails != 0;
}
#pragma comment(linker, "/alternatename:@Subject@12=??_GCEngineSurfaceCompositionManager@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:??1CEngineSurfaceCompositionManager@@UAE@XZ=@EndObject@4")
// The other names belong to functions of that file which this test does not call.
extern "C" void __cdecl Outside() { printf("a function outside the test was called\n"); exit(1); }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Outside")
#pragma comment(linker, "/alternatename:??0CEngineComponent@@QAE@XZ=_Outside")
#pragma comment(linker, "/alternatename:??0CGraphicDataBank@@QAE@XZ=_Outside")
#pragma comment(linker, "/alternatename:??0CResourceBank@@QAE@XZ=_Outside")
#pragma comment(linker, "/alternatename:??0CTextureManager@@QAE@XZ=_Outside")
#pragma comment(linker, "/alternatename:??0CVertexShader@@QAE@XZ=_Outside")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=_Outside")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Outside")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=_Outside")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=_Outside")
#pragma comment(linker, "/alternatename:??H@YI?AVCWideString@@ABV0@PBG@Z=_Outside")
#pragma comment(linker, "/alternatename:??_GCShaderBase@@MAEPAXI@Z=_Outside")
#pragma comment(linker, "/alternatename:??_GCVertexShader@@UAEPAXI@Z=_Outside")
#pragma comment(linker, "/alternatename:?AllocateTexture@CGPUScratchBufferTextureManager@@QAEJJABVC2DExtentsI@@JABVCPixelFormat@@K_N@Z=_Outside")
#pragma comment(linker, "/alternatename:?AllocteMemoryPage@CGPUScratchBufferTextureManager@@QAEJJ_N@Z=_Outside")
#pragma comment(linker, "/alternatename:?CountReferences@CVertexShader@@EAEKXZ=_Outside")
#pragma comment(linker, "/alternatename:?FrameEnd@CEngineSurfaceCompositionManager@@UAEXABVCEngineComponentParams@@@Z=_Outside")
#pragma comment(linker, "/alternatename:?FrameStart@CEngineComponent@@UAEXABVCEngineComponentParams@@@Z=_Outside")
#pragma comment(linker, "/alternatename:?GPDisplayManager@NEngineInternal@@3PAVCDisplayManager@@A=_Outside")
#pragma comment(linker, "/alternatename:?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A=_Outside")
#pragma comment(linker, "/alternatename:?GetBestAlphaTextureFormat@CDisplayManager@@QAE_NKAAVCPixelFormat@@@Z=_Outside")
#pragma comment(linker, "/alternatename:?GetBestCompressedAlphaTextureFormat@CDisplayManager@@QAE_NKAAVCPixelFormat@@@Z=_Outside")
#pragma comment(linker, "/alternatename:?GetBestCompressedBooleanAlphaTextureFormat@CDisplayManager@@QAE_NKAAVCPixelFormat@@@Z=_Outside")
#pragma comment(linker, "/alternatename:?GetBestCompressedOpaqueTextureFormat@CDisplayManager@@QAE_NKAAVCPixelFormat@@@Z=_Outside")
#pragma comment(linker, "/alternatename:?GetBestOpaqueTextureFormat@CDisplayManager@@QAE_NKAAVCPixelFormat@@_N@Z=_Outside")
#pragma comment(linker, "/alternatename:?GetBestSignedTextureFormat@CDisplayManager@@QAE_NKAAVCPixelFormat@@@Z=_Outside")
#pragma comment(linker, "/alternatename:?GetConsoleEnableFunctionName@CEngineComponent@@UAE?AVCCharString@@XZ=_Outside")
#pragma comment(linker, "/alternatename:?GetDebugName@CShaderBase@@MBE?AVCCharString@@XZ=_Outside")
#pragma comment(linker, "/alternatename:?GetVertexShader@CShaderResource@@QBE?AVCVertexShader@@ABVCCharString@@@Z=_Outside")
#pragma comment(linker, "/alternatename:?Initialise@CGraphicDataBank@@QAEXABVCGraphicDataBankInit@@@Z=_Outside")
#pragma comment(linker, "/alternatename:?LoadNewScene@CEngineSurfaceCompositionManager@@UAE_NABVCEngineComponentLoadNewSceneParams@@@Z=_Outside")
#pragma comment(linker, "/alternatename:?OnReleaseDefaultPoolResources@CEngineSurfaceCompositionManager@@UAEXXZ=_Outside")
#pragma comment(linker, "/alternatename:?OnRestoreDefaultPoolResources@CEngineComponent@@UAE_NXZ=_Outside")
#pragma comment(linker, "/alternatename:?PausedWorldFrameUpdate@CEngineComponent@@UAEXXZ=_Outside")
#pragma comment(linker, "/alternatename:?PeekSceneFilterFlags@CEngineSurfaceCompositionManager@@UBEKXZ=_Outside")
#pragma comment(linker, "/alternatename:?PostLayerRender@CEngineComponent@@UAEXABVCEngineComponentRenderParams@@@Z=_Outside")
#pragma comment(linker, "/alternatename:?PreLayerRender@CEngineComponent@@UAEXABVCEngineComponentRenderParams@@@Z=_Outside")
#pragma comment(linker, "/alternatename:?Render@CEngineComponent@@UAEXABVCEngineComponentRenderParams@@@Z=_Outside")
#pragma comment(linker, "/alternatename:?SetNonCached@CBankFileAsync@@QAEX_N@Z=_Outside")
#pragma comment(linker, "/alternatename:?WorldFrameUpdate@CEngineComponent@@UAEX_N@Z=_Outside")
