// Behaviour test for 0x004E2763, the destructor of CTCDHeroSuit, over stand-ins of its members: SuitParts is freed, PDef released, then the base destroyed.
#include <cstdio>
static int g_freed = 0, g_destroyed = 0, g_base = 0;
static void free_x(void* p) { ++g_freed; }
struct CHeroSuitDefModel { virtual void v00() { } virtual void Destroy() { ++g_destroyed; } long m_refCount; void Release() { if (--m_refCount == 0) Destroy(); } };
struct CDefPointerModel { CHeroSuitDefModel* m_p; ~CDefPointerModel() { if (m_p) { m_p->Release(); m_p = 0; } } };
class CBaseModel { public: unsigned char _pad[0x0c]; ~CBaseModel() { ++g_base; } };
struct CSuitPartsModel { void* m_p; ~CSuitPartsModel() { if (m_p != 0) free_x(m_p); } };
struct CHeroSuitModel : CBaseModel { CDefPointerModel PDef; CSuitPartsModel SuitParts; ~CHeroSuitModel() { } };
int main() { CHeroSuitDefModel res; res.m_refCount = 1; int parts; { CHeroSuitModel m; m.PDef.m_p = &res; m.SuitParts.m_p = &parts; } if (g_freed != 1 || g_destroyed != 1 || g_base != 1) { std::printf("004e2763_TEST FAIL\n"); return 1; }
    res.m_refCount = 2; { CHeroSuitModel m; m.PDef.m_p = &res; m.SuitParts.m_p = 0; } if (g_freed != 1 || g_destroyed != 1 || res.m_refCount != 1 || g_base != 2) { std::printf("004e2763_TEST FAIL\n"); return 1; } std::printf("004e2763_TEST PASS\n"); return 0; }