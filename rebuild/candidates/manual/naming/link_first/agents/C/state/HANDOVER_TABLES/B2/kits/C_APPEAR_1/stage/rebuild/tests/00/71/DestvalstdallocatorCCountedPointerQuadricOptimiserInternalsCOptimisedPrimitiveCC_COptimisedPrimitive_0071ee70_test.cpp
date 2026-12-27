// Behaviour test for 0x0071EE70: CCountedPointer<CTCAppearanceMorphBase::CMeshMorphSet>::~CCountedPointer() -- the count goes down by one; at zero the data and the count block are deleted
// It links the row's own object. Expected from the code of Fable.exe: the count goes down by one; at zero the function in the block deletes the data and the block itself is deleted; then both members are zero. An empty pointer changes nothing.
// The callees are stand-ins that note their turn.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[1024]; static char g_object[0x300], g_thing[0x100], g_graphic[0x80];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
static void Log(const char* what, const void* where) { sprintf(g_log + strlen(g_log), "%s+%x ", what, (unsigned)((const char*)where - g_object)); }      // with the offset in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
void operator delete(void* block) { if (block) sprintf(g_log + strlen(g_log), "delete:%x ", (unsigned)(size_t)block); }
// The block behind a counted pointer: the count, the data and the function that deletes them.
struct Info { long Count; void (__fastcall *DeleteFunc)(void* data); void* Data; };
static void __fastcall DeleteData(void* data) { sprintf(g_log + strlen(g_log), "data:%x ", (unsigned)(size_t)data); }
extern "C" void __fastcall Function(void* pointer);
#pragma comment(linker, "/alternatename:@Function@4=??1?$CCountedPointer@VCMeshMorphSet@CTCAppearanceMorphBase@@@@QAE@XZ")
int main()
{
    for (int count = 0; count < 4; ++count) {
        static Info info; info.Count = count; info.Data = (void*)0x7100; info.DeleteFunc = DeleteData; memset(g_object, 0xAB, sizeof g_object); At<int>(g_object, 0) = count ? 0x7100 : 0; At<Info*>(g_object, 4) = count ? &info : 0;
        Function(g_object); char want[64]; want[0] = 0; if (count == 1) sprintf(want, "data:7100 delete:%x ", (unsigned)(size_t)&info); EXPECT(want);
        CHECK(!count || info.Count == count - 1); CHECK(At<int>(g_object, 0) == 0 && At<int>(g_object, 4) == 0 && (unsigned char)g_object[8] == 0xAB);
    }
    printf(g_fails ? "0071ee70_TEST FAIL\n" : "PASS_0071ee70\n");
    return g_fails ? 1 : 0;
}
