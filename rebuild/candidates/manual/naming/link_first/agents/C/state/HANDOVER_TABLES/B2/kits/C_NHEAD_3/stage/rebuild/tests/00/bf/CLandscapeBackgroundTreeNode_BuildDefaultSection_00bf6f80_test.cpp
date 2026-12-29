// Behaviour test for 0x00BF6F80: CLandscapeBackgroundTreeNode::BuildDefaultSection(x, y, width, height)
// The rectangle, the marks of the load records 1 to 7, the block and its owner, all arguments of the patch constructor, the box in world units; also when no block is given.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self, void*, long x, long y, long width, long height);
#pragma comment(linker, "/alternatename:@Function@24=?BuildDefaultSection@CLandscapeBackgroundTreeNode@@QAEXJJJJ@Z")
static char g_node[0xE8], g_map[0x18], g_info[0x64], g_patch[0x11C];
extern "C" void* __fastcall New(unsigned int size, void* owner) { CHECK(size == 0x11C && owner == g_node); Log("new"); return g_patch; }
extern "C" void* __fastcall Construct(void* self, void*, void* parent, float minZ, float maxZ, long x, long y, long width, long height, long band, long a, long b, const void* u, const void* v, long c, long d, long e)
{ CHECK(self == g_patch && parent == g_node && minZ == -5.0f && maxZ == 9.0f && x == 11 && y == 22 && width == 33 && height == 44 && band == 1 && !a && !b && !u && !v && !c && !d && !e); Log("construct"); return self; }
extern "C" void __fastcall Build(void* self) { CHECK(self == g_patch && At<void*>(g_node, 0xa0) == (void*)0x5A5A5A5A); Log("build"); }
#pragma comment(linker, "/alternatename:??2CLandscapeBackgroundPatch@@SIPAXIPAVCMovableResource@@@Z=@New@8")
#pragma comment(linker, "/alternatename:??0CLandscapeBackgroundPatch@@QAE@PAVCLandscapeBackgroundTreeNode@@MMJJJJJJJPBVCSubPatchTreeLODLockElement@@1JJJ@Z=@Construct@68")
#pragma comment(linker, "/alternatename:?BuildDefaultSection@CLandscapeBackgroundPatch@@QAEXXZ=@Build@4")
int main()
{
    memset(g_node, 0x5A, sizeof g_node); At<void*>(g_node, 0xa4) = g_map; At<void*>(g_map, 0x14) = g_info; At<unsigned short>(g_info, 0x60) = 1000; At<unsigned short>(g_info, 0x62) = 2000; At<float>(g_node, 0xb0) = -5.0f; At<float>(g_node, 0xbc) = 9.0f;
    Function(g_node, 0, 11, 22, 33, 44); EXPECT("new construct build ");
    CHECK(At<unsigned short>(g_node, 0xd8) == 11 && At<unsigned short>(g_node, 0xda) == 22 && At<unsigned short>(g_node, 0xdc) == 33 && At<unsigned short>(g_node, 0xde) == 44 && At<void*>(g_node, 0xa0) == g_patch);
    for (int i = 0; i < 8; ++i) { CHECK(g_node[0x18 + 16 * i] == (i ? 1 : 0x5A)); CHECK(At<long>(g_node, 0xc + 16 * i) == 0x5A5A5A5A && g_node[0x19 + 16 * i] == 0x5A); }
    static const float box[6] = { 1011.0f, 2022.0f, 0.0f, 1044.0f, 2066.0f, 0.0f }; for (int k = 0; k < 6; ++k) CHECK(At<float>(g_node, 0xa8 + 4 * k) == box[k]);
    CHECK(At<long>(g_node, 0x8c) == 0x5A5A5A5A && At<long>(g_node, 0xc0) == 0x5A5A5A5A && At<long>(g_node, 0xe0) == 0x5A5A5A5A);
    printf(g_fails ? "00bf6f80_TEST FAIL\n" : "00bf6f80_TEST PASS\n");
    return g_fails ? 1 : 0;
}
