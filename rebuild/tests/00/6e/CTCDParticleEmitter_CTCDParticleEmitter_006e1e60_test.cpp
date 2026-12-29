// Behaviour test for 0x006E1E60, the implicit destructor of CTCDParticleEmitter. It links the row's object.
// The creation parameters go first (one user less; for the last one the delete function gets the parameters and then the block is deleted; both words are cleared), then
//   AttachmentPosName +0x28, PAttachedToThing +0x1C, PEmitter +0x14, EmitterName +0x0C, then the CTCBase part. Nothing else of the object is written.
#include <cstdio>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@4=??1CTCDParticleEmitter@@UAE@XZ")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@PointerDestroy@4")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDestroy@4")
#pragma comment(linker, "/alternatename:??1CTCBase@@UAE@XZ=@BaseDestroy@4")

struct Block { unsigned long Count; void (__fastcall* Delete)(void*); void* Data; };
static union { unsigned char Bytes[0x48]; void* Words[0x12]; } g_object;      // sizeof CTCDParticleEmitter (Ego_r.pdb)
static Block g_block; static int g_parameters; static bool g_cleared;
static char g_log[96];
static void Note(const char* what, int offset) { if (std::strlen(g_log) < 80) std::sprintf(g_log + std::strlen(g_log), "%s%x ", what, offset); }
extern "C" void __fastcall Run(void* object);
extern "C" void __fastcall PointerDestroy(unsigned char* p) { Note("p", int(p - g_object.Bytes)); }
extern "C" void __fastcall StringDestroy(unsigned char* p) { Note("s", int(p - g_object.Bytes)); if (g_object.Words[0xF] || g_object.Words[0x10]) g_cleared = false; }
extern "C" void __fastcall BaseDestroy(unsigned char* p) { Note("base", int(p - g_object.Bytes)); }
static void __fastcall DeleteParameters(void* p) { Note(p == &g_parameters && g_block.Count == 0 ? "o" : "BAD", 0); }
void operator delete(void* p) { Note(p == &g_block ? "b" : "BAD", 0); }

static bool Try(unsigned long users, const char* wanted, unsigned long left)
{
    std::memset(&g_object, 0xCD, sizeof g_object); g_log[0] = 0; g_cleared = true;
    g_block.Count = users; g_block.Delete = DeleteParameters; g_block.Data = &g_parameters;
    g_object.Words[0xF] = users ? &g_parameters : 0; g_object.Words[0x10] = users ? &g_block : 0;
    unsigned char before[0x48]; std::memcpy(before, g_object.Bytes, sizeof before); std::memset(before + 0x3C, 0, 8);
    Run(&g_object);
    bool good = !std::strcmp(g_log, wanted) && g_cleared && g_block.Count == left && !std::memcmp(before, g_object.Bytes, sizeof before);
    if (!good) std::printf("006e1e60_TEST FAIL users %lu, log %s\n", users, g_log);
    return good;
}

int main()
{
    if (!Try(0, "s28 p1c p14 sc base0 ", 0) || !Try(1, "o0 b0 s28 p1c p14 sc base0 ", 0) || !Try(3, "s28 p1c p14 sc base0 ", 2)) return 1;
    std::printf("006e1e60_TEST PASS\n");
    return 0;
}
