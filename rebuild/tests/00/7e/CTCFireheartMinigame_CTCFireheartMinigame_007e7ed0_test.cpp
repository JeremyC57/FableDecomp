// Behaviour test for 0x007E7ED0, the implicit destructor of CTCFireheartMinigame. It links the row's object.
// The definition loses a user (Delete, slot 1 of its table, for the last one); every handle of the vector is destroyed in turn (slot 0 with 0) and the block goes to free; the counted
//   implementation of ScriptData loses a user (delete function, then the block, for the last one); ScriptData gets the table of its base before ~CBaseObject; the CTCBase part is last.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@4=??1CTCFireheartMinigame@@UAE@XZ")
#pragma comment(linker, "/alternatename:??1CBaseObject@@MAE@XZ=@ObjectDestroy@4")
#pragma comment(linker, "/alternatename:??1CTCBase@@UAE@XZ=@BaseDestroy@4")
#pragma comment(linker, "/alternatename:_g_baseTable=??_7CScriptGameResourceObjectBase@@6B@")
#pragma comment(linker, "/alternatename:?Validate@CBaseObject@@UBEXXZ=_Unexpected")

struct Block { unsigned long Count; void (__fastcall* Delete)(void*); void* Data; };
struct Definition { void* const* Table; unsigned long Count; };
struct Handle { void* const* Table; void* Data; };
extern "C" { extern void* const g_baseTable[]; void Unexpected() { std::printf("007e7ed0_TEST FAIL unexpected call\n"); std::exit(2); } }
static union { unsigned char Bytes[0x9C]; void* Words[0x27]; } g_object;     // sizeof CTCFireheartMinigame in Fable.exe (static assert of its engine header; Ego_r.pdb has 0xA0)
static Definition g_def; static Handle g_handles[4]; static Block g_block; static int g_script; static bool g_running;
static char g_log[128];
static void Note(const char* what, int n) { if (std::strlen(g_log) < 110) std::sprintf(g_log + std::strlen(g_log), "%s%x ", what, n); }
extern "C" void __fastcall Run(void* object);
static void __fastcall Wrong(void*) { Note("WRONG", 0); }
static void __fastcall DefDelete(Definition* def) { Note(def == &g_def && def->Count == 0 ? "def" : "BAD", 0); }
static void* __fastcall HandleDestroy(Handle* handle, int, unsigned int flags) { Note(flags ? "BAD" : "h", int(handle - g_handles)); return handle; }
static void __fastcall ScriptDelete(void* p) { Note(p == &g_script && g_block.Count == 0 ? "o" : "BAD", 0); }
void operator delete(void* p) { Note(p == &g_block ? "b" : "BAD", 0); }
extern "C" void __cdecl free(void* p) { if (g_running) Note(p == g_handles ? "free" : "BAD", 0); }
extern "C" void __fastcall ObjectDestroy(void** p) { Note(p[0] == (const void*)g_baseTable && !g_object.Words[0x20] && !g_object.Words[0x21] ? "object" : "BAD", int((unsigned char*)p - g_object.Bytes)); }
extern "C" void __fastcall BaseDestroy(unsigned char* p) { Note("base", int(p - g_object.Bytes)); }
static void* const g_defTable[3] = { (void*)Wrong, (void*)DefDelete, (void*)Wrong };
static void* const g_handleTable[2] = { (void*)HandleDestroy, (void*)Wrong };

static bool Try(unsigned long defUsers, int handles, bool vector, unsigned long scriptUsers, const char* wanted)
{
    std::memset(&g_object, 0xCD, sizeof g_object); g_log[0] = 0;
    g_def.Table = g_defTable; g_def.Count = defUsers; for (int i = 0; i < 4; ++i) g_handles[i].Table = g_handleTable;
    g_block.Count = scriptUsers; g_block.Delete = ScriptDelete; g_block.Data = &g_script;
    void** w = g_object.Words;
    w[0x26] = defUsers ? &g_def : 0;                                                                    // PDef +0x98
    w[0x23] = vector ? g_handles : 0; w[0x24] = vector ? g_handles + handles : 0; w[0x25] = vector ? g_handles + 4 : 0;   // Handles +0x8C
    w[0x20] = scriptUsers ? &g_script : 0; w[0x21] = scriptUsers ? &g_block : 0;                        // ScriptData.PImp +0x80
    unsigned char before[0x78]; std::memcpy(before, g_object.Bytes, sizeof before);
    g_running = true; Run(&g_object); g_running = false;
    bool good = !std::strcmp(g_log, wanted) && !std::memcmp(before, g_object.Bytes, sizeof before)
        && g_def.Count == (defUsers ? defUsers - 1 : 0) && g_block.Count == (scriptUsers ? scriptUsers - 1 : 0);
    if (!good) std::printf("007e7ed0_TEST FAIL %lu %d %lu, log %s\n", defUsers, handles, scriptUsers, g_log);
    return good;
}

int main()
{
    if (!Try(0, 0, false, 0, "object78 base0 ")) return 1;
    if (!Try(1, 3, true, 1, "def0 h0 h1 h2 free0 o0 b0 object78 base0 ")) return 1;
    if (!Try(2, 0, true, 3, "free0 object78 base0 ")) return 1;
    std::printf("007e7ed0_TEST PASS\n");
    return 0;
}
