// Behaviour test for CLandscapeBackgroundPatch::Render (0x00BE6F70), compiled from the row itself over the shared headers.
// Checked: an empty patch (PolyCountIncDegenerates 0) returns false and touches nothing; otherwise the call order (capture block, pixel
// shader, vertex shader, the two user constants, world transform, buffers, the patch draw, a buffer pair and one draw per bridge strip that has a vertex
// buffer, capture block end) and every argument; the inline render-state setters (UV modes of stages 0 and 1, specular off, Z write on,
// and on the alpha-fade path source / dest blend mode and alpha blend on) through CRenderStateManager's desired values, bookmark stack
// and update list; the alpha-fade decision (LOD band 1, not the default section, a foreground patch at (MapX >> 4, MapY >> 4) whose
// ForegroundCanDraw bit is set) and the returned flag; the world transform = identity moved to the camera position; the second constant
// = (0, 0, 0, 1). Not exercised: the SeaTexture fallback of a patch without a texture (the CGraphicInfoFrame::GetFrame expansion).
// The managers are raw zeroed memory laid out as retail reads them; every out-of-line callee is a recording test double.
#include <stdio.h>
#include <string.h>
#define private public
#define protected public
#include "../src/compiled/00/be/CLandscapeBackgroundPatch_Render_00be6f70.cpp"
#undef private
#undef protected

namespace NEngineInternal {
    CEngineResourceManager* GPResourceManager; const CEnvironmentDef* GPEnvironmentDef; CRenderManager* GPRenderManager;
    CShaderRenderManager* GPShaderRenderManager; CEngineLandscapeRenderer* GPLandscapeRenderer; CEngineCamera* GPCamera;
}
CRenderStateManager* CRenderStateCaptureBlock::StateManager;
unsigned long CRenderStateManager::D3DTextureUVModeTable[4] = { 101, 102, 103, 104 };
unsigned long CRenderStateManager::D3DAlphaBlendModeTable[13] = { 201, 202, 203, 204, 205, 206, 207, 208, 209, 210, 211, 212, 213 };

enum { E_BEGIN = 1, E_END, E_PIXEL, E_VERTEX, E_CONST4, E_CONSTCOL, E_WORLD, E_SELVB, E_SELIB, E_DRAW, E_TRIS };
struct Event { int id; unsigned long a, b, c, d, e, f; };
static Event g_events[64]; static int g_count;
static float g_colour[4], g_world[12];
static void Log(int id, unsigned long a = 0, unsigned long b = 0, unsigned long c = 0, unsigned long d = 0, unsigned long e = 0, unsigned long f = 0)
{
    if (g_count < 64) { Event ev = { id, a, b, c, d, e, f }; g_events[g_count] = ev; }
    ++g_count;
}
static bool Is(int i, int id, unsigned long a = 0, unsigned long b = 0, unsigned long c = 0, unsigned long d = 0, unsigned long e = 0, unsigned long f = 0)
{
    const Event& ev = g_events[i];
    return i < g_count && ev.id == id && ev.a == a && ev.b == b && ev.c == c && ev.d == d && ev.e == e && ev.f == f;
}

void CRenderStateManager::RestoreCaptureBlock() { Log(E_END); }
void CShaderRenderManager::ApplyPixelShader(const CPixelShader& shader) { Log(E_PIXEL, (unsigned long)&shader); }
void CShaderRenderManager::ApplyVertexShader(const CVertexShader& shader, bool flag) { Log(E_VERTEX, (unsigned long)&shader, flag); }
void CShaderRenderManager::SetUserVertexShaderConstant(unsigned long index, const C4DVector& value) { Log(E_CONST4, index, (unsigned long)&value); }
void CShaderRenderManager::SetUserVertexShaderConstant(unsigned long index, const CRGBFloatColour& value)
{
    Log(E_CONSTCOL, index); memcpy(g_colour, &value, sizeof(g_colour));
}
void CShaderRenderManager::SetWorldTransform(const CMatrix3x4& transform) { Log(E_WORLD); memcpy(g_world, &transform, sizeof(g_world)); }
void CRenderManagerCore::DrawCurrentBuffersIndexed(const CTexture** textures, unsigned long count, unsigned long min_index,
                                                   unsigned long vertex_count, unsigned long start_index, unsigned long triangle_count)
{
    Log(E_DRAW, (unsigned long)*textures, count, min_index, vertex_count, start_index, triangle_count);
}
void CRenderManagerCore::DrawCurrentBuffersAsIndexedTris(const CTexture** textures, unsigned long count, unsigned long min_index,
                                                         unsigned long vertex_count, unsigned long start_index, unsigned long triangle_count)
{
    Log(E_TRIS, (unsigned long)*textures, count, min_index, vertex_count, start_index, triangle_count);
}
// Doubles for the callees of the header inlines this TU emits out of line at /Od (PrepareForRender, GetFrame); none is reached.
static int g_unexpected;
void CShaderRenderManager::UpdateWorldSpaceTextureTransform() { } void CShaderRenderManager::UpdateWorldSpaceLighting() { }
void CShaderRenderManager::UpdateWorldSpaceFogTransform() { } void CShaderRenderManager::UpdatePixelShaderConstants() { }
void CShaderRenderManager::UpdatePixelShader() { } void CShaderRenderManager::UpdateObjectSpaceTextureTransform() { }
void CShaderRenderManager::UpdateObjectSpaceLighting(unsigned long) { } void CShaderRenderManager::UpdateObjectSpaceFogTransform() { }
void CShaderRenderManager::UpdateLocalisedSphereMapping() { } void CShaderRenderManager::UpdateLightGlobals() { }
void CShaderRenderManager::UpdateFogColour() { } void CShaderRenderManager::UpdateCombinedProjectionTransform() { }
void CShaderRenderManager::UpdateCameraPos() { } void CShaderRenderManager::UpdateBoneTransform() { }
void CShaderRenderManager::UpdateAmbient() { } void CShaderRenderManager::ResetWorldTransform() { }
void CShaderRenderManager::SetVSConstants(long, const void*, unsigned long) { }
void CGraphicFrameData::Uninitialise() { ++g_unexpected; }
void CResource::ListRemove() { ++g_unexpected; }
void CResource::ListInsert(CResource*, CResource*) { ++g_unexpected; }
bool CGraphicInfoFrame::InternalGetFrameForcedLoading(unsigned long) const { ++g_unexpected; return false; }
// The CFrameData constructor is only named by the unreached GetFrame copy; a definition here would pull in the whole CResource vtable.
extern "C" void TestUnreachedCtor() { ++g_unexpected; }
#pragma comment(linker, "/alternatename:??0CFrameData@CGraphicInfoFrame@@QAE@PBV1@@Z=_TestUnreachedCtor")
void CGraphicInfoFrame::CFrameData::BeginLoading(unsigned long, unsigned long) { ++g_unexpected; }
bool __fastcall GFAssertFailed(const char*, const char*, const char*, unsigned long) { ++g_unexpected; return false; }

// A stand-in IDirect3DDevice9: only SetStreamSource (vtable slot 100) and SetIndices (slot 104) are reached, through the inline
// SelectVertexBuffer / SelectIndexBuffer.
static long __stdcall FakeSetStreamSource(void*, unsigned int stream, void* buffer, unsigned int offset, unsigned int stride)
{
    Log(E_SELVB, stream, (unsigned long)buffer, offset, stride); return 0;
}
static long __stdcall FakeSetIndices(void*, void* buffer) { Log(E_SELIB, (unsigned long)buffer); return 0; }
static void* g_deviceVtable[128]; static void** g_device = g_deviceVtable;
static unsigned char g_rm[sizeof(CRenderManager)], g_srm[sizeof(CShaderRenderManager)], g_lr[sizeof(CEngineLandscapeRenderer)];
static unsigned char g_cam[sizeof(CEngineCamera)], g_patch[sizeof(CLandscapeBackgroundPatch)], g_node[0x200];
static unsigned char g_vb[5][0x40], g_ib[5][0x40];
static CEngineLandscapeMap g_map; static CEngineLandscapePatch g_fg[16];
static CTexture* const g_texture = (CTexture*)0x00C0FFEE;

static CRenderManager* RM() { return (CRenderManager*)g_rm; }
static CLandscapeBackgroundPatch* Patch() { return (CLandscapeBackgroundPatch*)g_patch; }
static CVertexBufferWin32* VB(int i) { return (CVertexBufferWin32*)g_vb[i]; }
static CIndexBuffer* IB(int i) { return (CIndexBuffer*)g_ib[i]; }
static int Fail(int code) { printf("LANDSCAPE_BACKGROUND_PATCH_RENDER_TEST FAIL %d\n", code); return 1; }

static void SetUp()
{
    memset(g_rm, 0, sizeof(g_rm)); memset(g_srm, 0, sizeof(g_srm)); memset(g_lr, 0, sizeof(g_lr)); memset(g_cam, 0, sizeof(g_cam));
    memset(g_patch, 0, sizeof(g_patch)); memset(g_node, 0, sizeof(g_node)); memset(g_vb, 0, sizeof(g_vb)); memset(g_ib, 0, sizeof(g_ib));
    memset(&g_map, 0, sizeof(g_map)); memset(g_fg, 0, sizeof(g_fg)); memset(g_events, 0, sizeof(g_events));
    g_count = 0; g_unexpected = 0;
    NEngineInternal::GPRenderManager = RM(); NEngineInternal::GPShaderRenderManager = (CShaderRenderManager*)g_srm;
    NEngineInternal::GPLandscapeRenderer = (CEngineLandscapeRenderer*)g_lr; NEngineInternal::GPCamera = (CEngineCamera*)g_cam;
    NEngineInternal::GPResourceManager = 0; NEngineInternal::GPEnvironmentDef = 0;
    CRenderStateCaptureBlock::StateManager = RM();
    g_deviceVtable[100] = (void*)FakeSetStreamSource; g_deviceVtable[104] = (void*)FakeSetIndices;
    RM()->PD3DDevice = (IDirect3DDevice9*)&g_device;
    for (int k = 0; k < 5; ++k) { VB(k)->PVertexBuffer = (IDirect3DVertexBuffer9*)(0x1000 + k); VB(k)->Stride = 24; IB(k)->PD3DIndexBuffer = (IDirect3DIndexBuffer9*)(0x2000 + k); }
    RM()->CurrentBookmarkMask = 1;
    CLandscapeBackgroundPatch* p = Patch();
    p->Parent = (CLandscapeBackgroundTreeNode*)g_node; p->Parent->Map = &g_map;
    p->Texture = g_texture; p->VertexBuffer = VB(0); p->IndexBuffer = IB(0);
    p->VertexCount = 300; p->PolyCountIncDegenerates = 500; p->IsDefaultSection = true;
    g_map.Patches = g_fg; g_map.PatchGridWidth = 4; g_map.PatchGridHeight = 4;
    C3DVector& camera = const_cast<C3DVector&>(NEngineInternal::GPCamera->PeekCameraPos());
    camera.X = 10.0f; camera.Y = 20.0f; camera.Z = 30.0f;
}
// The common tail from the constants on, starting at event i; bridges = bitmask of the strips expected.
static int CheckTail(int i, int bridges)
{
    CEngineLandscapeRenderer* lr = NEngineInternal::GPLandscapeRenderer;
    if (!Is(i++, E_CONST4, 0, (unsigned long)&lr->GetSettings().BackgroundFadeTransform)) return 1;
    if (!Is(i++, E_CONSTCOL, 1) || g_colour[0] != 0.0f || g_colour[1] != 0.0f || g_colour[2] != 0.0f || g_colour[3] != 1.0f) return 2;
    static const float world[12] = { 1, 0, 0, 0, 1, 0, 0, 0, 1, 10, 20, 30 };
    if (!Is(i++, E_WORLD) || memcmp(g_world, world, sizeof(world)) != 0) return 3;
    if (!Is(i++, E_SELVB, 0, 0x1000, 0, 24) || !Is(i++, E_SELIB, 0x2000)) return 4;
    if (!Is(i++, E_DRAW, (unsigned long)g_texture, 1, 0, 300, 0, 500)) return 5;
    for (int b = 0; b < 4; ++b) {
        if (!(bridges & (1 << b))) continue;
        if (!Is(i++, E_SELVB, 0, 0x1001 + b, 0, 24) || !Is(i++, E_SELIB, 0x2001 + b)) return 6;
        if (!Is(i++, E_TRIS, (unsigned long)g_texture, 1, 0, (unsigned long)((b + 2) * 10), 0, (unsigned long)(b + 7))) return 7;
    }
    if (!Is(i++, E_END) || i != g_count) return 8;
    return 0;
}
static void AddBridge(int b)
{
    CLandscapeBackgroundPatch* p = Patch();
    p->BridgeVertexBuffers[b] = VB(b + 1); p->BridgeIndexBuffers[b] = IB(b + 1); p->BridgePolyCount[b] = (unsigned short)(b + 7);
    VB(b + 1)->Length = (b + 2) * 10 * 24;
}

int main()
{
    CRenderManager* rm = RM();
    // Case 1: nothing to draw.
    SetUp();
    Patch()->PolyCountIncDegenerates = 0;
    if (Patch()->Render(false) || g_count != 0 || rm->StateStackSize != 0 || rm->StateUpdateListSize != 0 || rm->CurrentBookmarkMask != 1)
        return Fail(1);

    // Case 2: the default section, two bridge strips: plain vertex shader, no alpha states.
    SetUp();
    AddBridge(0); AddBridge(2);
    if (Patch()->Render(true)) return Fail(2);
    CEngineLandscapeRenderer* lr = NEngineInternal::GPLandscapeRenderer;
    if (rm->CurrentBookmarkMask != 2) return Fail(3);                       // the capture block opened (shifted) once
    if (!Is(0, E_PIXEL, (unsigned long)&lr->GetBackgroundPixelShader())) return Fail(4);
    if (!Is(1, E_VERTEX, (unsigned long)&lr->GetBackgroundVertexShader(), 0)) return Fail(5);
    if (int r = CheckTail(2, 5)) return Fail(10 + r);
    if (rm->DeviceState.TextureUVModeU[0].DesiredState != CRenderStateManager::D3DTextureUVModeTable[TEXTURE_UV_MIRROR] ||
        rm->DeviceState.TextureUVModeV[0].DesiredState != CRenderStateManager::D3DTextureUVModeTable[TEXTURE_UV_CLAMP] ||
        rm->DeviceState.TextureUVModeU[1].DesiredState != CRenderStateManager::D3DTextureUVModeTable[TEXTURE_UV_CLAMP] ||
        rm->DeviceState.TextureUVModeV[1].DesiredState != CRenderStateManager::D3DTextureUVModeTable[TEXTURE_UV_CLAMP]) return Fail(20);
    if (rm->DeviceState.ZBufferWriteEnable.DesiredState != 1 || rm->DeviceState.SpecularEnable.DesiredState != 0) return Fail(21);
    // Five states changed (specular stays 0: no entry): each bookmarked with the block's mask, stacked with its old value, queued once.
    // (Stack entry 0 is the capture block's own marker.)
    if (rm->StateStackSize != 6 || rm->StateUpdateListSize != 5) return Fail(22);
    if (rm->StateStack[1].State != &rm->DeviceState.TextureUVModeU[0] || rm->StateStack[1].Value != 0 ||
        rm->StateStack[2].State != &rm->DeviceState.TextureUVModeV[0] || rm->StateStack[5].State != &rm->DeviceState.ZBufferWriteEnable)
        return Fail(23);
    if (rm->StateUpdateList[0] != &rm->DeviceState.TextureUVModeU[0] || rm->StateUpdateList[4] != &rm->DeviceState.ZBufferWriteEnable ||
        !rm->DeviceState.TextureUVModeU[0].DirtyListFlag || rm->DeviceState.TextureUVModeU[0].BookmarkMask != 2) return Fail(24);
    if (rm->DeviceState.AlphaBlendEnable.DesiredState != 0 || rm->DeviceState.SourceAlphaBlendMode.DesiredState != 0) return Fail(25);

    // Case 3: LOD band 1 over a foreground patch that can draw: the alpha-fade path.
    SetUp();
    Patch()->IsDefaultSection = false; Patch()->LODBand = 1; Patch()->MapX = 2 * 16 + 5; Patch()->MapY = 3 * 16 + 1;
    g_fg[3 * 4 + 2].ForegroundCanDraw = true;
    if (!Patch()->Render(false)) return Fail(30);
    if (!Is(0, E_PIXEL, (unsigned long)&lr->GetBackgroundPixelShader())) return Fail(31);
    if (!Is(1, E_VERTEX, (unsigned long)&lr->GetBackgroundAlphaVertexShader(), 0)) return Fail(32);
    if (int r = CheckTail(2, 0)) return Fail(40 + r);
    if (rm->DeviceState.SourceAlphaBlendMode.DesiredState != CRenderStateManager::D3DAlphaBlendModeTable[ALPHA_BLEND_SRC_ALPHA] ||
        rm->DeviceState.DestAlphaBlendMode.DesiredState != CRenderStateManager::D3DAlphaBlendModeTable[ALPHA_BLEND_ZERO] ||
        rm->DeviceState.AlphaBlendEnable.DesiredState != 1) return Fail(33);
    if (rm->StateStackSize != 9 || rm->StateUpdateListSize != 8) return Fail(34);

    // Case 4: the same patch, but the foreground patch cannot draw / another cell can / no patch array / LOD band 2.
    SetUp();
    Patch()->IsDefaultSection = false; Patch()->LODBand = 1; Patch()->MapX = 2 * 16 + 5; Patch()->MapY = 3 * 16 + 1;
    g_fg[3 * 4 + 2].TexturesLoaded = true; g_fg[3 * 4 + 2].HasForegroundVB = true; g_fg[3 * 4 + 2].InForegroundRange = true;
    g_fg[3 * 4 + 3].ForegroundCanDraw = true; g_fg[2 * 4 + 2].ForegroundCanDraw = true;
    if (Patch()->Render(false) || !Is(1, E_VERTEX, (unsigned long)&lr->GetBackgroundVertexShader(), 0) || CheckTail(2, 0)) return Fail(50);
    if (rm->DeviceState.AlphaBlendEnable.DesiredState != 0 || rm->StateStackSize != 6) return Fail(51);
    SetUp();
    Patch()->IsDefaultSection = false; Patch()->LODBand = 1; g_map.Patches = 0;
    if (Patch()->Render(false) || !Is(1, E_VERTEX, (unsigned long)&lr->GetBackgroundVertexShader(), 0) || CheckTail(2, 0)) return Fail(52);
    SetUp();
    Patch()->IsDefaultSection = false; Patch()->LODBand = 2; g_fg[0].ForegroundCanDraw = true;
    if (Patch()->Render(false) || !Is(1, E_VERTEX, (unsigned long)&lr->GetBackgroundVertexShader(), 0) || CheckTail(2, 0)) return Fail(53);

    // Case 5: a state already at its target value is left alone (no stack entry, not queued).
    SetUp();
    rm->DeviceState.TextureUVModeU[0].DesiredState = CRenderStateManager::D3DTextureUVModeTable[TEXTURE_UV_MIRROR];
    rm->DeviceState.ZBufferWriteEnable.DesiredState = 1;
    if (Patch()->Render(false) || CheckTail(2, 0)) return Fail(60);
    if (rm->StateStackSize != 4 || rm->StateUpdateListSize != 3 || rm->DeviceState.TextureUVModeU[0].DirtyListFlag) return Fail(61);
    if (g_unexpected) return Fail(70);
    printf("LANDSCAPE_BACKGROUND_PATCH_RENDER_TEST PASS\n");
    return 0;
}
