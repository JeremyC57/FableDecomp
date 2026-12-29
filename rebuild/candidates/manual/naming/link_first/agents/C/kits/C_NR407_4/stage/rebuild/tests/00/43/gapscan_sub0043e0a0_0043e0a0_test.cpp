// Behaviour test for 0x0043E0A0, the implicit destructor of CMiniMapDisplay::CMarkerInfo. It links the row's object.
// The intelligent pointer PThing at +0 is destroyed once; the function writes nothing of the object itself.
#include <cstdio>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@4=??1CMarkerInfo@CMiniMapDisplay@@QAE@XZ")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@PointerDestroy@4")

struct Object { unsigned char Bytes[0x10]; };          // sizeof CMiniMapDisplay::CMarkerInfo (Ego_r.pdb)
extern "C" void __fastcall Run(Object* object);
static Object g_object; static int g_pointers, g_bad;
void operator delete(void*) { g_bad = 1; }
extern "C" void __fastcall PointerDestroy(Object* object) { if (object != &g_object) g_bad = 1; ++g_pointers; }

int main()
{
    std::memset(&g_object, 0xCD, sizeof g_object); Object before = g_object;
    Run(&g_object);
    if (g_bad || g_pointers != 1 || std::memcmp(&before, &g_object, sizeof before)) { std::printf("FAIL_0043e0a0\n"); return 1; }
    std::printf("PASS_0043e0a0\n");
    return 0;
}
