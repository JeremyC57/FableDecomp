// Behaviour test for 0x004BD200: NGraphicAppearance::CTCGraphicAppearance::WasRenderedLastFrame() const -- yes when the definition forces it or a movie runs, else the flag, brought up to date when it is old
// The definition is held by a count that goes up and down again; frames before, at and after the last rendering.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" bool __fastcall Function(const void* self);
#pragma comment(linker, "/alternatename:@Function@4=?WasRenderedLastFrame@CTCGraphicAppearance@NGraphicAppearance@@QBE_NXZ")
static unsigned char g_appearance[0x60], g_thing[0x80], g_world[0xA0], g_def[0x50]; static void *g_defTable[4], *g_scriptTable[0x190]; static void** g_script = g_scriptTable; static bool g_movie, g_seen; static long g_frame; static int g_deleted;
static void __stdcall Wrong() { CHECK(!"wrong slot"); }
static void __fastcall Delete(void* self) { CHECK(self == g_def); ++g_deleted; }
static bool __fastcall Movie(const void* self) { CHECK(self == &g_script); Log("movie"); return g_movie; }
extern "C" void* __fastcall World(const void* self) { CHECK(self == g_appearance); return g_world; }
extern "C" long __fastcall GetFrame() { return g_frame; }
extern "C" void __fastcall Update(const void* self) { CHECK(self == g_appearance); Log("update"); g_appearance[0x59] = (unsigned char)((g_appearance[0x59] & ~0x40) | (g_seen ? 0x40 : 0)); }
#pragma comment(linker, "/alternatename:?GetWorld@CTCBase@@IBEAAVCWorld@@XZ=@World@4")
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@GetFrame@0")
#pragma comment(linker, "/alternatename:?UpdateRenderedLastFrameFlag@CTCGraphicAppearance@NGraphicAppearance@@IBEXXZ=@Update@4")
int main()
{
    char* const level = Here();
    int i; for (i = 0; i < 4; ++i) g_defTable[i] = (void*)Wrong; g_defTable[1] = (void*)Delete; for (i = 0; i < 0x190; ++i) g_scriptTable[i] = (void*)Wrong; g_scriptTable[0x62C / 4] = (void*)Movie; At<void*>(g_appearance, 4) = g_thing; At<void*>(g_world, 0x38) = &g_script; g_frame = 10;
    for (int def = 0; def < 5; ++def) for (int movie = 0; movie < 2; ++movie) for (int updated = 8; updated < 12; ++updated) for (int started = 7; started < 12; ++started) for (int flag = 0; flag < 2; ++flag) for (int seen = 0; seen < 2; ++seen) {
        memset(g_def, def == 2 ? 0xFB : 0, sizeof g_def); At<void**>(g_def, 0) = g_defTable; At<long>(g_def, 4) = def == 3 ? 0 : def == 4 ? -1 : 5; g_def[0x43] = (unsigned char)(def == 2 ? 0xFB : def ? 4 : 0); At<void*>(g_thing, 0x70) = def ? g_def : 0; if (def > 2) g_def[0x43] = 0; g_deleted = 0;
        g_movie = movie != 0; g_seen = seen != 0; At<long>(g_appearance, 0x54) = updated; At<long>(g_world, 0x8C) = started; g_appearance[0x59] = (unsigned char)(flag ? 0xFF : 0xBF);
        const bool forced = def == 1, update = !forced && !movie && updated < 10 && started + 1 < 10; Dirty(); const bool result = Function(g_appearance); CHECK(result == (forced || movie || (update ? seen : flag))); EXPECT(forced ? "" : update ? "movie update " : "movie ");
        if (def) CHECK(At<long>(g_def, 4) == (def == 3 ? 0 : def == 4 ? -1 : 5) && g_deleted == (def > 2)); }
    CHECK(Here() == level);
    printf(g_fails ? "004bd200_TEST FAIL\n" : "004bd200_TEST PASS\n");
    return g_fails ? 1 : 0;
}
