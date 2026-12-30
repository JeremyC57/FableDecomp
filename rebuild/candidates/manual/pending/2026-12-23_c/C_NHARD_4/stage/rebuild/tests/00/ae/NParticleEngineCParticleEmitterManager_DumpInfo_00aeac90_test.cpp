// Behaviour test for 0x00AEAC90, NParticleEngine::CParticleEmitterManager::DumpInfo. It links the row's own object.
// Expected from the code of Fable.exe: for every node of the list at +0x00, in order, "Emitter <name>" and " Pos(<x>, <y>, <z>)\r\n" (name at +0x140, position at
// +0xD4, each number as a double with precision 6), then for as many particle systems as GetNoParticles returns "\tSystem\r\n" and "\t\tDead\r\n" (bit 2 of the byte
// at +0x50) or "\t\tAlive\r\n"; after the last node the file is opened with the given name, access 4 and 2, the whole text saved once, the file closed. Every string
// is destroyed. The strings, the file and GetNoParticles are stand-ins that note what they are given.
#include <stdio.h>
#include <string.h>
#include <string>
typedef std::string Text;
static int g_fails, g_live, g_closed, g_saves, g_opened, g_base, g_wide; static Text g_saved; static const void* g_name; static void* g_file;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static Text& T(void** s) { return **(Text**)s; }
static void** Make(void** s, const Text& t) { *s = new Text(t); ++g_live; return s; }
extern "C" void** __fastcall StringCtor(void** s) { return Make(s, ""); }
extern "C" void __fastcall StringDtor(void** s) { delete *(Text**)s; *s = 0; --g_live; }
extern "C" void** __fastcall AddString(void** s, void*, void** other) { T(s) += T(other); return s; }
extern "C" void** __fastcall AddChars(void** s, void*, const char* other) { T(s) += other; return s; }
extern "C" void** __fastcall StringPlusString(void** r, void** a, void** b) { return Make(r, T(a) + T(b)); }
extern "C" void** __fastcall StringPlusChars(void** r, void** a, const char* b) { return Make(r, T(a) + b); }
extern "C" void** __fastcall CharsPlusString(void** r, const char* a, void** b) { return Make(r, a + T(b)); }
extern "C" void** __fastcall FloatToString(void** r, long precision, double n) { char b[64]; sprintf(b, "%.*f", (int)precision, n); return Make(r, b); }
extern "C" long __fastcall NoParticles(const unsigned char* emitter) { return *(const long*)(emitter + 0x160); }    // the fixture keeps the number in a field that DumpInfo does not read
extern "C" void* __fastcall FileCtor(void* f, void*, const void* name, int access, unsigned long share) { CHECK(access == 4 && share == 2); g_name = name; g_file = f; ++g_opened; return f; }
extern "C" void __fastcall SaveToFile(void** s, void*, void* f) { CHECK(f == g_file && !g_closed); g_saved = T(s); ++g_saves; }
extern "C" void __fastcall FileClose(void* f) { CHECK(f == g_file && g_saves == 1); ++g_closed; }
extern "C" void __fastcall WideDtor(void* s) { CHECK(s == (char*)g_file + 0x18 && g_closed == 1); ++g_wide; }
extern "C" void __fastcall FileBaseDtor(void* f) { CHECK(f == g_file && g_wide == 1); ++g_base; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@StringCtor@4")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDtor@4")
#pragma comment(linker, "/alternatename:??YCCharString@@QAEABV0@ABV0@@Z=@AddString@12")
#pragma comment(linker, "/alternatename:??YCCharString@@QAEABV0@PBD@Z=@AddChars@12")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@ABV0@0@Z=@StringPlusString@12")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@ABV0@PBD@Z=@StringPlusChars@12")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@PBDABV0@@Z=@CharsPlusString@12")
#pragma comment(linker, "/alternatename:?GFFloatToCharString@@YI?AVCCharString@@NJ@Z=@FloatToString@16")
#pragma comment(linker, "/alternatename:?GetNoParticles@CParticleEmitter@NParticleEngine@@QBEJXZ=@NoParticles@4")
#pragma comment(linker, "/alternatename:??0CDiskFileWin32@@QAE@ABVCWideString@@W4FileAccessType@@K@Z=@FileCtor@20")
#pragma comment(linker, "/alternatename:?SaveToFile@CCharString@@QBEXAAVCAFile@@@Z=@SaveToFile@12")
#pragma comment(linker, "/alternatename:?Close@CDiskFileWin32@@UAEXXZ=@FileClose@4")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@WideDtor@4")
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=@FileBaseDtor@4")
extern "C" void __cdecl Unused() { CHECK(false); }                                  // what only the class table of CDiskFileWin32 uses
#pragma comment(linker, "/alternatename:??_GCDiskFileWin32@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?Clone@CDiskFileWin32@@UBEPAVCAFile@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetAlignment@CAFile@@UBEJXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetFileInformation@CDiskFileWin32@@UAE?AVCFileInformation@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPathname@CDiskFileWin32@@UBE?AVCWideString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPosition@CDiskFileWin32@@UBEJXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsIOFinished@CAFile@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsOpen@CDiskFileWin32@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MovePosition@CDiskFileWin32@@UAEXJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?Open@CDiskFileWin32@@UAEXABVCWideString@@W4FileAccessType@@K@Z=_Unused")
#pragma comment(linker, "/alternatename:?Read@CDiskFileWin32@@UAEXPAXJPAVCASuspendableProcess@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetLength@CDiskFileWin32@@UAEXJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetPosition@CDiskFileWin32@@UAEXJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?Write@CDiskFileWin32@@UAEXPBXJPAVCASuspendableProcess@@@Z=_Unused")
extern "C" void __fastcall Function(void* manager, void* edx, const void* fileName);
#pragma comment(linker, "/alternatename:@Function@12=?DumpInfo@CParticleEmitterManager@NParticleEngine@@QAEXABVCWideString@@@Z")
struct Node { Node* next; Node* prev; unsigned char* emitter; void* info; };
struct Pointer { unsigned char* data; void* info; };
static void Emitter(unsigned char* e, const char* name, float x, float y, float z, Pointer* systems, long n)
{
    memset(e, 0xCC, 0x16C); *(Pointer**)(e + 0x08) = systems; Make((void**)(e + 0x140), name); *(long*)(e + 0x160) = n;
    *(float*)(e + 0xD4) = x; *(float*)(e + 0xD8) = y; *(float*)(e + 0xDC) = z;
}
static void Run(Node* head, const char* expected)
{
    void* manager[2] = { head, (void*)0xCCCCCCCC }; int name = 0, live = g_live;
    g_closed = g_saves = g_opened = g_base = g_wide = 0; g_saved = "?"; g_name = 0; g_file = 0;
    Function(manager, 0, &name);
    CHECK(g_saved == expected); CHECK(g_name == &name); CHECK(g_opened == 1 && g_saves == 1 && g_closed == 1 && g_wide == 1 && g_base == 1); CHECK(g_live == live);
}
int main()
{
    static unsigned char s[3][0x70], e[2][0x16C];
    memset(s, 0, sizeof(s)); s[0][0x50] = 0xFB; s[1][0x50] = 0x04; s[2][0x50] = 0x00;    // every bit but Dead; only Dead; none
    Pointer systems[3]; for (int i = 0; i < 3; ++i) { systems[i].data = s[i]; systems[i].info = 0; }
    Emitter(e[0], "Fire", 1.5f, -2.0f, 0.25f, systems, 3); Emitter(e[1], "Smoke", 0.0f, 1024.0f, -0.5f, 0, 0);
    Node head, a, b; head.next = &a; a.next = &b; b.next = &head; head.prev = &b; b.prev = &a; a.prev = &head;
    head.emitter = 0; a.emitter = e[0]; b.emitter = e[1]; head.info = a.info = b.info = 0;
    Run(&head, "Emitter Fire Pos(1.500000, -2.000000, 0.250000)\r\n\tSystem\r\n\t\tAlive\r\n\tSystem\r\n\t\tDead\r\n\tSystem\r\n\t\tAlive\r\n"
               "Emitter Smoke Pos(0.000000, 1024.000000, -0.500000)\r\n");
    head.next = head.prev = &head; Run(&head, "");                                  // no emitter: an empty text is saved
    printf(g_fails ? "00aeac90_TEST FAIL\n" : "00aeac90_TEST PASS\n");
    return g_fails ? 1 : 0;
}
