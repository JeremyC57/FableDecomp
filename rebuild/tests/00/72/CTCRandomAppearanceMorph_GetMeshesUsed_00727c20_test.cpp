// Behaviour test for 0x00727C20: CTCRandomAppearanceMorph::GetMeshesUsed(std::vector<CMeshInfo>& meshes) const -- adds the main graphic and every part of the morph set, with the size of the main
// It links the row's own object. Expected from the code of Fable.exe: one entry for the main graphic and one for every part of the morph set (16 bytes each, the mesh first), all with the size of the main graphic and the bit of a primary mesh; the list grows when it is full.
// The callees are stand-ins that note their turn.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[1024]; static char g_object[0x300], g_thing[0x100], g_graphic[0x80];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
static void Log(const char* what, const void* where) { sprintf(g_log + strlen(g_log), "%s+%x ", what, (unsigned)((const char*)where - g_object)); }      // with the offset in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
// The list of meshes: STLport's vector with entries of 12 bytes. Memory comes from the C library; free only notes the block.
struct Mesh { long Index; float Size; unsigned char Primary; char Rest[3]; }; struct Meshes { Mesh* First; Mesh* Last; Mesh* End; };
extern "C" void __fastcall Function(void* component, void* edx, Meshes* meshes);
static int g_frees;
extern "C" void __cdecl free(void* block) { ++g_frees; }
static void Check(const Mesh& mesh, long index) { CHECK(mesh.Index == index && mesh.Size == 2.5f && (mesh.Primary & 1)); }
#pragma comment(linker, "/alternatename:@Function@12=?GetMeshesUsed@CTCRandomAppearanceMorph@@UBEXAAV?$vector@VCMeshInfo@NGraphicAppearance@@V?$allocator@VCMeshInfo@NGraphicAppearance@@@std@@@std@@@Z")
int main()
{
    At<void*>(g_thing, 0x64) = g_graphic; At<long>(g_graphic, 0x44) = 4711; At<float>(g_graphic, 0x48) = 9.0f; At<float>(g_graphic, 0x4C) = 2.5f; At<void*>(g_object, 4) = g_thing;
    for (int count = 0; count < 6; ++count) for (int room = 0; room < 8; ++room) {                                     // meshes to add, and entries that the list has room for beside its first one
        static Mesh own[16]; memset(own, 0, sizeof own); own[0].Index = -5; Meshes meshes = { own, own + 1, own + 1 + room }; g_frees = 0;
        static long parts[6][4]; for (int i = 0; i < 6; ++i) parts[i][0] = 100 + i; static void* set[6]; set[0] = parts; set[1] = parts + count; At<void*>(g_object, 0x10) = set;
        Function(g_object + 0xC, 0, &meshes);
        CHECK(meshes.Last - meshes.First == count + 2 && meshes.First[0].Index == -5 && (count + 1 > room) == (meshes.First != own) && (count + 1 > room) == (g_frees != 0)); Check(meshes.First[1], 4711);
        for (int j = 0; j < count; ++j) Check(meshes.First[2 + j], 100 + j);
    }
    printf(g_fails ? "00727c20_TEST FAIL\n" : "00727c20_TEST PASS\n");
    return g_fails ? 1 : 0;
}
