// Behaviour test for 0x006BE080 CMusicManager::RegisterMusic, linked with the row's object: for every entry of the sound definition the two paths (music folder and file name, .wma made .ogg) go into the map with gain and cache flag, offset 0; at the end the map is sorted once when it is marked.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <malloc.h>

#define NAME(plain, full) comment(linker, "/alternatename:" plain "=" full)     // the plain name stands for the full one of the engine
static int g_case;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (case %d, %d calls)\n", __LINE__, #c, g_case, g_calls); return 1; } } while (0)
struct SCall { int What; long A, B, C; };                               // a call of the row, in its order
static SCall g_call[256]; static int g_calls;
static void Log(int what, long a, long b, long c) { SCall& r = g_call[g_calls++ % 256]; r.What = what; r.A = a; r.B = b; r.C = c; }
#define LOG(what, a, b, c) Log(what, (long)(a), (long)(b), (long)(c))
static bool Is(int i, int what, long a, long b, long c) { const SCall& r = g_call[i]; return i < g_calls && r.What == what && r.A == a && r.B == b && r.C == c; }
#define IS(i, what, a, b, c) Is(i, what, (long)(a), (long)(b), (long)(c))
struct SText { const char* Text; };                                      // the string classes: the test keeps plain texts, made once and never given back
struct SPair { long Key; SText Src, Dst; float Gain, Offset; char Cache; };
struct SMap { SPair* Start; SPair* Finish; SPair* End; char Compare, Dirty, Pad[2]; };
struct SMusicEntry { long Id, Filename; float Gain; char Cache; };      // CMusicEntry
struct SPushed { char Src[64], Dst[64]; float Gain, Offset; int Cache; };
static SPushed g_pushed[8]; static char g_dirtyThen; static int g_live; static char g_text[8192]; static char* g_next;
static SText* Set(SText* to, const char* a, const char* b = "") { ++g_live; to->Text = g_next; strcpy(g_next, a); strcat(g_next, b); g_next += strlen(g_next) + 1; return to; }
extern "C" { int StringTable; }
extern "C" SText* __fastcall GetString(void* self, void*, SText* result, long id) { char b[32]; sprintf(b, self == &StringTable ? "music%d.wma" : "?", id); return Set(result, b); }
extern "C" SText* __fastcall ToWide(SText* self, void*, SText* result) { return Set(result, self->Text); }
extern "C" SText* __fastcall DVDDir(SText* result) { return Set(result, "dvd:"); }
extern "C" SText* __fastcall HDDir(SText* result) { return Set(result, "hd:"); }
extern "C" SText* __fastcall Join(SText* result, const SText& a, const SText& b) { return Set(result, a.Text, b.Text); }
extern "C" SText* __fastcall FromText(SText* self, void*, const wchar_t* text) { char b[32]; int i = 0; do b[i] = (char)text[i]; while (text[i++]); return Set(self, b); }
extern "C" SText* __fastcall CopyText(SText* self, void*, const SText& from) { return Set(self, from.Text); }
extern "C" void __fastcall DestroyText(SText* self) { --g_live; self->Text = "gone"; }
extern "C" void __fastcall Replace(SText* self, void*, const SText& what, const SText& by) { char* at = strstr((char*)self->Text, what.Text); if (at) memcpy(at, by.Text, strlen(by.Text)); }
extern "C" void __fastcall PushBack(SMap* self, void*, const SPair& p) { SPushed& q = g_pushed[g_calls]; strcpy(q.Src, p.Src.Text); strcpy(q.Dst, p.Dst.Text); q.Gain = p.Gain; q.Offset = p.Offset; q.Cache = p.Cache; LOG('B', self, p.Key, 0); }
static SMap* g_map;
extern "C" void __fastcall Sort(SPair* first, SPair* last, int compare) { LOG('S', first, last, compare & 0xff); g_dirtyThen = g_map ? g_map->Dirty : 0; }
#pragma NAME("??$sort@PAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@std@@YIXPAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@0@0V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@Z", "@Sort@12")
#pragma NAME("?sort@std@@YIXPAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@1@0V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@Z", "@Sort@12")
#pragma NAME("?GDefStringTable@@3VCDefStringTable@@A", "_StringTable")
#pragma NAME("?GetString@CDefStringTable@@QBE?AVCCharString@@J@Z", "@GetString@16")
#pragma NAME("?ToWideString@CCharString@@QBE?AVCWideString@@XZ", "@ToWide@12")
#pragma NAME("?GetDVDMusicDir@NResourceDirectoryNames@@YI?AVCWideString@@XZ", "@DVDDir@4")
#pragma NAME("?GetHDMusicDir@NResourceDirectoryNames@@YI?AVCWideString@@XZ", "@HDDir@4")
#pragma NAME("??H@YI?AVCWideString@@ABV0@0@Z", "@Join@12")
#pragma NAME("??0CWideString@@QAE@PBG@Z", "@FromText@12")
#pragma NAME("??0CWideString@@QAE@ABV0@@Z", "@CopyText@12")
#pragma NAME("??1CWideString@@QAE@XZ", "@DestroyText@4")
#pragma NAME("??1CCharString@@QAE@XZ", "@DestroyText@4")
#pragma NAME("?Replace@CWideString@@QAEXABV1@0@Z", "@Replace@16")
#pragma NAME("?push_back@?$vector@U?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@V?$allocator@U?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@@2@@std@@QAEXABU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@2@@Z", "@PushBack@12")
extern "C" void __fastcall RegisterMusic(void* self);
#pragma NAME("@RegisterMusic@4", "?RegisterMusic@CMusicManager@@IAEXXZ")

int main()
{
    static char manager[0x2c], def[0x60]; static SMusicEntry entries[4]; static SPair pairs[1]; SMap* map = (SMap*)(manager + 0x1c);
    for (int n = 0; n <= 4; ++n) for (int dirty = 0; dirty < 2; ++dirty) {
        g_case = n * 10 + dirty; g_calls = g_live = 0; g_next = g_text; memset(manager, 0x5a, sizeof manager); memset(def, 0x5a, sizeof def); int i;
        for (i = 0; i < 4; ++i) { entries[i].Id = 100 + i; entries[i].Filename = 40 + i; entries[i].Gain = 1.5f * i; entries[i].Cache = (char)(i % 2); }
        void* p = def; memcpy(manager + 0x18, &p, 4); SMusicEntry* range[2] = { entries, entries + n }; memcpy(def + 0x54, range, 8);
        map->Start = pairs; map->Finish = pairs + 1; map->Compare = 0x35; map->Dirty = (char)dirty; g_map = map;
        RegisterMusic(manager);
        for (i = 0; i < n; ++i) {
            char want[64]; const SPushed& q = g_pushed[i];
            CHECK(IS(i, 'B', map, 100 + i, 0) && q.Gain == 1.5f * i && q.Offset == 0.0f && q.Cache == i % 2);
            sprintf(want, "dvd:music%d.ogg", 40 + i); CHECK(strcmp(q.Src, want) == 0); sprintf(want, "hd:music%d.ogg", 40 + i); CHECK(strcmp(q.Dst, want) == 0);
        }
        bool sorts = n || dirty; CHECK(g_calls == n + sorts && (!sorts || IS(n, 'S', pairs, pairs + 1, 0x35)));
        CHECK(g_live == 0 && map->Dirty == 0 && manager[0x17] == 0x5a && manager[0x2a] == 0x5a);
    }
    puts("006be080_TEST PASS");
    return 0;
}
