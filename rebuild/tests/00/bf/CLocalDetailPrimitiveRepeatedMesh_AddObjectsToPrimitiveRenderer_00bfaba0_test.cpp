// Behaviour test for 0x00BFABA0: CLocalDetailPrimitiveRepeatedMesh::AddObjectsToPrimitiveRenderer() -- the handle takes a new primitive made from a fresh description
// It links the row's own object. Expected from the code of Fable.exe: the renderer makes the handle; the old primitive loses a reference, with a notice first when it was the last (slot 3) and Delete at zero (slot 1); the new one is taken over; then the temporary handle goes.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[256];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* primitive);
#pragma comment(linker, "/alternatename:@Function@4=?AddObjectsToPrimitiveRenderer@CLocalDetailPrimitiveRepeatedMesh@@UAEXXZ")
static char g_renderer[0x400]; extern "C" void* g_current; void* g_current = g_renderer;      // NEngineInternal::GPPrimitiveRenderer
#pragma comment(linker, "/alternatename:?GPPrimitiveRenderer@NEngineInternal@@3PAVCEnginePrimitiveRenderer@@A=_g_current")
static char g_primitive[0x60]; static void* g_desc;
extern "C" void* __fastcall Setup(void* primitive, void*, void* result) { Log("setup"); CHECK(primitive == g_primitive); memset(result, 0x5A, 0x68); return g_desc = result; }
#pragma comment(linker, "/alternatename:?SetupPrimitiveDesc@CLocalDetailPrimitiveRepeatedMesh@@AAE?AUCAddMeshDesc@NEnginePrimitiveManagerRepeatedStaticMeshes@@XZ=@Setup@12")
struct Object { void** Table; long Count; }; static Object g_old, g_new; static bool g_none; static void* g_result; static char g_known;
static void Say(const char* what, Object* o) { strcat(g_log, what); strcat(g_log, o == &g_old ? "-old " : o == &g_new ? "-new " : "-? "); }
static void __fastcall Wrong(void*) { CHECK(false); }
static void __fastcall Delete(Object* o) { Say("delete", o); CHECK(o->Count == 0); }
static void __fastcall NotifyReleased(Object* o, void*, void** handle) { Say("notify", o); CHECK(o->Count == 1 && handle[1] == o); }
static void* g_table[] = { (void*)Wrong, (void*)Delete, (void*)Wrong, (void*)NotifyReleased, (void*)Wrong };
extern "C" void* __fastcall Add(void* renderer, void*, void** result, void* desc) { Log("add"); CHECK(renderer == g_renderer && desc == g_desc); g_result = result; result[0] = &g_known; result[1] = g_none ? 0 : &g_new; return result; }
#pragma comment(linker, "/alternatename:?AddRepeatedStaticMesh@CEnginePrimitiveRenderer@@QAE?AVCEnginePrimitiveHandle@@ABUCAddMeshDesc@NEnginePrimitiveManagerRepeatedStaticMeshes@@@Z=@Add@16")
extern "C" void __fastcall BaseDestroyed(void* handle) { Log("base-"); CHECK(handle == g_result); }
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@BaseDestroyed@4")
void __cdecl operator delete(void*) { CHECK(false); }
int main()
{
    for (int old = 0; old < 4; ++old) for (int made = 0; made < 4; ++made) {               // count of the old primitive before (0: none), and of the new one when the renderer returns it
        memset(g_primitive, 0xAB, sizeof g_primitive); g_none = made == 0; g_old.Table = g_new.Table = g_table; g_old.Count = old; g_new.Count = made; At<void*>(g_primitive, 0x5C) = old ? &g_old : 0;
        Function(g_primitive); char want[128]; strcpy(want, "setup add "); if (old == 1) strcat(want, "notify-old delete-old "); strcat(want, "base- "); EXPECT(want);
        CHECK(At<void*>(g_primitive, 0x5C) == (made ? &g_new : 0)); CHECK(!old || g_old.Count == old - 1); CHECK(g_new.Count == made); CHECK(At<unsigned long>(g_primitive, 0x58) == 0xABABABABul && At<unsigned long>(g_primitive, 0x54) == 0xABABABABul);
    }
    printf(g_fails ? "00bfaba0_TEST FAIL\n" : "00bfaba0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
