// Behaviour test for 0x0098B860, run on the object of the row: CShaderRenderManager::CreateResource() -- 60 bytes for the resource, its constructor, 12 bytes for the count block,
// Initialise with this manager; ResourceManagers (+0x3A8) and the returned pointer hold one reference each. Room in the array or not (the array's own growth runs, from the same object).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[256]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran %s expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
struct Info { unsigned long RefCount; void (__fastcall *Delete)(void*); void* Data; };
struct Pointer { void* Data; Info* Count; };
struct Array { Pointer* Start; Pointer* Finish; Pointer* End; };
static unsigned char g_manager[0x3E8]; static void* g_resource; static void* g_deleted;
void* operator new(unsigned int size) { Log(size == 60 ? "new60" : size == 12 ? "new12" : "new?"); void* p = malloc(size); memset(p, 0xCD, size); if (size == 60) g_resource = p; return p; }
void operator delete(void* block) { Log("delete"); free(block); }
extern "C" void* __fastcall Constructor(void* self) { CHECK(self == g_resource); Log("constructor"); return self; }
extern "C" void __fastcall Initialise(void* self, void*, void* manager) { CHECK(self == g_resource && manager == g_manager); Log("initialise"); }
extern "C" void __fastcall DeleteData(void* data) { g_deleted = data; Log("deletedata"); }
#pragma comment(linker, "/alternatename:??0CShaderResource@@AAE@XZ=@Constructor@4")
#pragma comment(linker, "/alternatename:?Initialise@CShaderResource@@AAEXAAVCShaderRenderManager@@@Z=@Initialise@12")
#pragma comment(linker, "/alternatename:?DeleteData@?$CCountedPointer@VCShaderResource@@@@SIXPAX@Z=@DeleteData@4")
extern "C" Pointer* __fastcall Function(void* self, void*, Pointer* result);
#pragma comment(linker, "/alternatename:@Function@12=?CreateResource@CShaderRenderManager@@QAE?AV?$CCountedPointer@VCShaderResource@@@@XZ")
int main()
{
    for (int room = 0; room < 3; ++room) {                                             // free places in the array at the start
        memset(g_manager, 0x5A, sizeof g_manager); Array& array = *(Array*)(g_manager + 0x3A8); array.Start = array.Finish = array.End = 0;
        if (room) { array.Start = array.Finish = (Pointer*)malloc(room * sizeof(Pointer)); array.End = array.Start + room; }
        Pointer all[7];
        for (int n = 0; n < 7; ++n) {
            Pointer result = { 0, 0 }; CHECK(Function(g_manager, 0, &result) == &result); EXPECT("new60 constructor new12 initialise ");
            all[n] = result; CHECK(result.Data == g_resource && result.Count && result.Count->Data == g_resource && result.Count->RefCount == 2);
            CHECK(array.Finish - array.Start == n + 1 && array.End >= array.Finish);
            for (int i = 0; i <= n; ++i) CHECK(array.Start[i].Data == all[i].Data && array.Start[i].Count == all[i].Count && all[i].Count->RefCount == 2);   // the growth keeps the counts
        }
        for (int b = 0; b < 0x3E8; ++b) if (b < 0x3A8 || b >= 0x3B4) CHECK(g_manager[b] == 0x5A);   // nothing else of the manager changes
        all[3].Count->Delete(all[3].Data); CHECK(g_deleted == all[3].Data); EXPECT("deletedata ");  // the count block holds DeleteData of this pointer type
    }
    printf(g_fails ? "0098b860_TEST FAIL\n" : "0098b860_TEST PASS\n");
    return g_fails ? 1 : 0;
}
