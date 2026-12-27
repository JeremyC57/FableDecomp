// Behaviour test for 0x007A69F0: NGraphicAppearance::CTCGraphicAppearanceReplaceableMesh::ReplaceMeshByIndex(unsigned long index) -- the mesh of that index becomes the main graphic and the physics
// It links the row's own object. Expected from the code of Fable.exe: the index is kept and the flag set; the graphic of that index (14 bytes) becomes the main graphic, which is then marked as changed (4); the physics component gets the same graphic, and the thing the message.
// The callees are stand-ins that note their turn.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[1024]; static char g_object[0x300], g_thing[0x100], g_graphic[0x80];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
static void Log(const char* what, const void* where) { sprintf(g_log + strlen(g_log), "%s+%x ", what, (unsigned)((const char*)where - g_object)); }      // with the offset in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void* Table0[];
#pragma comment(linker, "/alternatename:_Table0=??_7CMessageOnMeshReplaced@NTCMessages@@6B@")
extern "C" void __fastcall Function(void* object, void* edx, unsigned long index);
struct Entry { long type; void* component; }; static char g_graphics[4][14], g_physics[4]; static int g_index;
extern "C" void __fastcall SetAsChanged(void* graphic, void*, unsigned long reasons) { Log("changed"); CHECK(graphic == g_graphic && reasons == 4 && !memcmp(g_graphic + 0x44, g_graphics[g_index], 14)); }
#pragma comment(linker, "/alternatename:?SetAsChanged@CTCGraphicAppearance@NGraphicAppearance@@QAEXK@Z=@SetAsChanged@12")
extern "C" void __fastcall SetPhysicsMesh(void* physics, void*, const void* graphic) { Log("physics"); CHECK(physics == g_physics && graphic == g_graphics[g_index]); }
#pragma comment(linker, "/alternatename:?SetPhysicsMeshInfoFromGraphic@CTCPhysicsBase@@QAEXABVCEngineGraphic@@@Z=@SetPhysicsMesh@12")
extern "C" void __fastcall Send(void* thing, void*, void* message) { Log("send"); CHECK(thing == g_thing && At<void**>(message, 0) == Table0); }
#pragma comment(linker, "/alternatename:?SendMessageW@CThing@@QAEXABVCMessageBase@NTCMessages@@@Z=@Send@12")
extern "C" void* __fastcall Created(void* message) { Log("message"); return message; }
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=@Created@4")
extern "C" void __fastcall Gone(void* message) { Log("gone"); }
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@Gone@4")
#pragma comment(linker, "/alternatename:@Function@12=?ReplaceMeshByIndex@CTCGraphicAppearanceReplaceableMesh@NGraphicAppearance@@QAEXK@Z")
extern "C" void __cdecl Unused() { CHECK(false); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:?GetType@CMessageBase@NTCMessages@@UBEKXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetType@CMessageOnMeshReplaced@NTCMessages@@UBEKXZ=_Unused")
void operator delete(void*) { CHECK(false); }
int main()
{
    static Entry entries[3] = { { 1, 0 }, { 2, g_physics }, { 5, 0 } }; At<unsigned long>(g_thing, 0x20) = 0x26; At<void*>(g_thing, 0x44) = entries; At<void*>(g_thing, 0x48) = entries + 3;      // the component 2 is the physics
    At<void*>(g_thing, 0x64) = g_graphic; static char def[0x34]; At<void*>(def, 0x28) = g_graphics; for (int i = 0; i < 4 * 14; ++i) ((char*)g_graphics)[i] = (char)(i + 1);
    for (g_index = 0; g_index < 4; ++g_index) {
        memset(g_object, 0xAB, sizeof g_object); At<void*>(g_object, 4) = g_thing; At<void*>(g_object, 0x1C) = def; memset(g_graphic, 0xEE, sizeof g_graphic);
        Function(g_object, 0, g_index); EXPECT("changed physics message send gone "); CHECK(At<long>(g_object, 0x14) == g_index && At<unsigned char>(g_object, 0x10) == 1 && (unsigned char)g_graphic[0x43] == 0xEE && (unsigned char)g_graphic[0x52] == 0xEE);
    }
    printf(g_fails ? "007a69f0_TEST FAIL\n" : "007a69f0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
