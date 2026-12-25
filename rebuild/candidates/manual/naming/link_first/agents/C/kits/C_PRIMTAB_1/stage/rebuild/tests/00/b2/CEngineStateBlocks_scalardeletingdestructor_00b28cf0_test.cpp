// behaviour test for 0x00B28CF0, linked against the built unit (constructor 0x00B28BC0 and the deleting destructor in slot 0 of its table): the component base is
// built once, each of the ten state blocks reaches its own Apply through its own table, and slot 0 runs the base destructor and returns the object
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CENGINESTATEBLOCKS
#include "engine/CEngineStateBlocks.h"
#include <cstdio>
#include <cstring>
#include <new>
static int g_ctor = 0, g_dtor = 0, g_mask = 0;
static const void* g_self = 0;
CEngineComponent::CEngineComponent() { ++g_ctor; }
CEngineComponent::~CEngineComponent() { ++g_dtor; g_self = this; }
void CEngineComponent::FrameStart(const CEngineComponentParams&) { }
void CEngineComponent::FrameEnd(const CEngineComponentParams&) { }
bool CEngineComponent::LoadNewScene(const CEngineComponentLoadNewSceneParams&) { return false; }
void CEngineComponent::Render(const CEngineComponentRenderParams&) { }
void CEngineComponent::PreLayerRender(const CEngineComponentRenderParams&) { }
void CEngineComponent::PostLayerRender(const CEngineComponentRenderParams&) { }
void CEngineComponent::WorldFrameUpdate(bool) { }
void CEngineComponent::PausedWorldFrameUpdate() { }
static CCharString* g_name = 0;
CCharString::CCharString(const CCharString&) { }
CCharString::~CCharString() { }
CCharString CEngineComponent::GetConsoleEnableFunctionName() { return *g_name; }
void CEngineComponent::OnReleaseDefaultPoolResources() { }
bool CEngineComponent::OnRestoreDefaultPoolResources() { return true; }
unsigned long CEngineStateBlocks::PeekSceneFilterFlags() const { return 0x1234; }
void CEngineStateBlockSolid::Apply() { g_mask |= 1; }
void CEngineStateBlockSolid2X::Apply() { g_mask |= 2; }
void CEngineStateBlockAlpha::Apply() { g_mask |= 4; }
void CEngineStateBlockAlpha2X::Apply() { g_mask |= 8; }
void CEngineStateBlockAdditiveAlpha::Apply() { g_mask |= 0x10; }
void CEngineStateBlockAddSmoothAlpha::Apply() { g_mask |= 0x20; }
void CEngineStateBlockAlpha2XTFactor::Apply() { g_mask |= 0x40; }
void CEngineStateBlockDiffuseOnly::Apply() { g_mask |= 0x80; }
void CEngineStateBlockDiffuse2X::Apply() { g_mask |= 0x100; }
void CEngineStateBlockDiffuseEnv2X::Apply() { g_mask |= 0x200; }
typedef void* (__fastcall* TDelete)(void* self, int edx, unsigned int flags);
typedef void (__fastcall* TApply)(void* self);
typedef unsigned long (__fastcall* TFlags)(const void* self);
int main()
{
    unsigned long buf[0x34 / 4 + 1];
    std::memset(buf, 0xCD, sizeof(buf));
    CEngineStateBlocks* p = new (buf) CEngineStateBlocks;
    bool ok = (void*)p == (void*)buf && sizeof(*p) == 0x34 && g_ctor == 1 && buf[0x34 / 4] == 0xCDCDCDCDu;
    for (int i = 0; ok && i < 10; ++i) {
        g_mask = 0;
        ((TApply)(*(void***)&buf[3 + i])[0])(&buf[3 + i]);
        ok = g_mask == 1 << i;
    }
    ok = ok && ((TFlags)(*(void***)buf)[10])(p) == 0x1234;
    ok = ok && ((TDelete)(*(void***)buf)[0])(p, 0, 0) == p && g_dtor == 1 && g_self == p;
    std::printf(ok ? "PASS_00b28cf0\n" : "FAIL_00b28cf0\n");
    return !ok;
}
