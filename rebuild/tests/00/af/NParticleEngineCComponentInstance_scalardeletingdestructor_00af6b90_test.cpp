// Links the row's object: the scalar deleting destructor of CComponentInstance. The reference on the component goes back: at the last one the block's function gets the component and the block is freed; then both words are
// empty, the base's destructor runs (bound here) and with bit 0 of the flags the object is freed. The object's address comes back, nothing beside it changes.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Info { long Count; void (__fastcall* Delete)(void* data); void* Data; };
struct Component { const void* Table; void* Object; Info* Refs; unsigned long Active; };
static char g_log[8]; static int g_logs = 0; static void* g_who[8]; static bool g_empty = false; static void Log(char c, void* p) { g_log[g_logs] = c; g_who[g_logs++] = p; g_log[g_logs] = 0; }
static void __fastcall DeleteData(void* data) { Log('C', data); }
extern "C" void __fastcall BaseDestroy(void* self, int) { g_empty = ((Component*)self)->Object == 0 && ((Component*)self)->Refs == 0; Log('B', self); }
void __cdecl operator delete(void* p) { Log('F', p); }
extern "C" void* __fastcall Row(void* self, int, unsigned int flags);
#pragma comment(linker, "/alternatename:@Row@12=??_GCComponentInstance@NParticleEngine@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@BaseDestroy@8")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=_Never")
int main()
{
    int f, k, i; static const unsigned int flags[8] = { 0, 1, 2, 3, 4, 5, 0x100, 0xFFFFFFFF }; static const long counts[6] = { 0, 1, 2, 7, 0x100, -1 };     // 0: no block
    for (f = 0; f < 8; ++f) for (k = 0; k < 6; ++k) {
        unsigned long mem[8]; for (i = 0; i < 8; ++i) mem[i] = 0x5A5A5A5A; Component* object = (Component*)&mem[2]; int data = 5, other = 6; Info info = { counts[k], DeleteData, &data };
        object->Object = &other; object->Refs = counts[k] ? &info : 0; g_logs = 0; g_log[0] = 0; g_empty = false; bool freed = (flags[f] & 1) != 0, last = counts[k] == 1;
        CHECK(Row(object, 0, flags[f]) == object && g_empty); CHECK(std::strcmp(g_log, last ? (freed ? "CFBF" : "CFB") : freed ? "BF" : "B") == 0);
        if (last) CHECK(g_who[0] == &data && g_who[1] == &info); CHECK(g_who[last ? 2 : 0] == object && (!freed || g_who[last ? 3 : 1] == object));
        CHECK(info.Count == (counts[k] ? counts[k] - 1 : 0) && info.Delete == DeleteData && info.Data == &data);
        for (i = 0; i < 8; ++i) CHECK(mem[i] == (i == 3 || i == 4 ? 0 : 0x5A5A5A5A));
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00af6b90_TEST PASS\n");
    return 0;
}
