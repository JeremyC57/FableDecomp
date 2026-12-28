// Behaviour test for 0x007B7B60: CTCOverheadDisplay::OnCreate() -- asks the definition of its thing for the overhead display definition
// A thing with and without a definition, the definition number 0, and a definition that nobody else holds.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?OnCreate@CTCOverheadDisplay@@UAEXXZ")
static char g_self[0x40]; static void* g_manager[2]; static void* g_table[8]; static char g_base[0x80], g_def[2][0x120]; static long g_number; static bool g_known = true;
static void __fastcall Wrong(void*) { ++g_fails; printf("unexpected virtual call\n"); exit(1); }
static void __fastcall Delete(void* d) { Log(d == g_base ? "base-gone" : d == g_def[0] ? "def-gone" : "def2-gone"); }
static void SetDefinitions(long base, long def, long def2)            // what others hold of the three definitions; 0 = the row's own handle is the last
{
    for (int i = 0; i < 8; ++i) g_table[i] = (void*)Wrong; g_table[1] = (void*)Delete; memset(g_base, 0, sizeof g_base); memset(g_def, 0, sizeof g_def);
    At<void*>(g_base, 0) = At<void*>(g_def[0], 0) = At<void*>(g_def[1], 0) = g_table; At<long>(g_base, 4) = base; At<long>(g_def[0], 4) = def; At<long>(g_def[1], 4) = def2;
}
extern "C" void* __fastcall GetManager(const void* self) { CHECK(self == g_self); return g_manager; }
extern "C" void** __fastcall GetConstDefinition(void* manager, void*, void** result, long index) { CHECK(manager == g_manager && index == g_number); *result = g_known ? g_base : 0; if (g_known) ++At<long>(g_base, 4); return result; }
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@GetManager@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@GetConstDefinition@16")
static char g_thing[0xC0];
class COverheadDisplayDef; template<class T> class CDefPointer; class CDefClassBase { public: template<class T> bool GetSubDef(CDefPointer<const T>* result) const; };      // defined in C++: /alternatename does not bind this name
template<> bool CDefClassBase::GetSubDef<COverheadDisplayDef>(CDefPointer<const COverheadDisplayDef>* result) const { CHECK((void*)this == g_base && (char*)result == g_self + 0x18); Log("subdef"); return true; }
int main()
{
    static const long numbers[] = { 0, 1, 0x1234, 0xFFFF };
    for (int k = 0; k < 16; ++k) {
        int others = k >> 1 & 1; g_known = k & 1; g_number = numbers[k >> 2]; SetDefinitions(others, 5, 5); memset(g_self, 0x5A, sizeof g_self); memset(g_thing, 0x5A, sizeof g_thing); At<void*>(g_self, 4) = g_thing; At<unsigned short>(g_thing, 0x8C) = (unsigned short)g_number; char before[sizeof g_self]; memcpy(before, g_self, sizeof before);
        bool runs = g_known && g_number; Function(g_self); EXPECT(!runs ? "" : others ? "subdef " : "subdef base-gone "); CHECK(!memcmp(before, g_self, sizeof before) && At<long>(g_base, 4) == others);
    }
    printf(g_fails ? "007b7b60_TEST FAIL\n" : "007b7b60_TEST PASS\n");
    return g_fails ? 1 : 0;
}
