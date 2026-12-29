// Behaviour test for 0x00417A58: CMainGameComponent::InitSound() -- registers the sound banks that the two sound definitions name
// No sound manager; definitions with none to five banks of each kind; files .lut, .lug and others, from disc or not; other holders of the definitions or none. The copy of the lookup is called alone, too.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[8192]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { if (++g_fails < 20) printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
#pragma warning(disable: 4101 4035)
static void LogF(const char* format, ...) { char line[400]; va_list v; va_start(v, format); vsprintf(line, format, v); va_end(v); if (strlen(g_log) + strlen(line) + 2 < sizeof g_log) Log(line); }
struct Text { char Chars[120]; }; static int g_strings;                   // the text object behind a CCharString; how many CCharStrings live
static void NewText(Text** self, const char* text) { Text* t = (Text*)malloc(sizeof(Text)); strcpy(t->Chars, text); *self = t; ++g_strings; }
extern "C" void* __fastcall MakeString(Text** self, void*, const char* text, long length) { CHECK(length == -1); NewText(self, text); return self; }
extern "C" void __fastcall FreeString(Text** self) { CHECK(*self != 0); free(*self); *self = 0; --g_strings; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
static void* g_defTable[16]; static char g_defs[3][0xC0]; static long g_others;   // definitions by number; what others hold of each
static void __fastcall Wrong(void*) { ++g_fails; printf("unexpected virtual call\n"); exit(1); }
static void __fastcall DeleteDefinition(void* d) { LogF("gone%d", ((char*)d - g_defs[0]) / 0xC0); }
static void SetDefinitions(long others)
{
    int i; g_others = others; for (i = 0; i < 16; ++i) g_defTable[i] = (void*)Wrong; g_defTable[1] = (void*)DeleteDefinition; memset(g_defs, 0, sizeof g_defs);
    for (i = 0; i < 3; ++i) { At<void*>(g_defs[i], 0) = g_defTable; At<long>(g_defs[i], 4) = others; }
}
static bool DefinitionsFree() { for (int i = 0; i < 3; ++i) if (At<long>(g_defs[i], 4) != g_others) return false; return true; }

static char g_want[8192]; static void Want(const char* format, ...) { char line[400]; va_list v; va_start(v, format); vsprintf(line, format, v); va_end(v); strcat(g_want, line); strcat(g_want, " "); }

extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?InitSound@CMainGameComponent@@IAEXXZ")
extern "C" { void* g_soundManager; }
static char g_self[0x40], g_manager[8], g_definitions[8]; static void* g_bankTable[8]; struct Bank { void** Table; long ID; } g_bank;
// wide strings: one pointer, 0 for the empty text
static int g_wides; struct Wide { wchar_t* Chars; };
static const wchar_t* W(const Wide* w) { return w->Chars ? w->Chars : L""; }
static void NewWide(Wide* self, const wchar_t* a, const wchar_t* b) { size_t n = wcslen(a) + wcslen(b); self->Chars = 0; if (n) { self->Chars = (wchar_t*)malloc(2 * n + 2); wcscpy(self->Chars, a); wcscat(self->Chars, b); } ++g_wides; }
static void SetWide(Wide* self, const wchar_t* a) { Wide n; NewWide(&n, a, L""); free(self->Chars); *self = n; --g_wides; }
extern "C" void* __fastcall MakeWide(Wide* self) { NewWide(self, L"", L""); return self; }
extern "C" void* __fastcall CopyWide(Wide* self, void*, const Wide* from) { NewWide(self, W(from), L""); return self; }
extern "C" void __fastcall FreeWide(Wide* self) { free(self->Chars); self->Chars = (wchar_t*)1; --g_wides; }
extern "C" void* __fastcall AssignWide(Wide* self, void*, const Wide* from) { SetWide(self, W(from)); return self; }
extern "C" void* __fastcall AssignWideText(Wide* self, void*, const wchar_t* from) { SetWide(self, from); return self; }
extern "C" void* __fastcall AddWide(Wide* result, const Wide* a, const Wide* b) { NewWide(result, W(a), W(b)); return result; }
extern "C" void* __fastcall AddWideText(Wide* result, const Wide* a, const wchar_t* b) { NewWide(result, W(a), b); return result; }
namespace std {                                                            // the text of a wide string is the first thing in its object
template<class T> class char_traits; template<class T> class allocator; template<class C, class T, class A> class basic_string;
template<class C, class T, class A> bool __cdecl operator==(const basic_string<C, T, A>& a, const C* b);
template<> bool __cdecl operator==(const basic_string<unsigned short, char_traits<unsigned short>, allocator<unsigned short> >& a, const unsigned short* b) { return !wcscmp((const wchar_t*)&a, (const wchar_t*)b); }
}
extern "C" void* __fastcall DialogueDir(Wide* result) { NewWide(result, L"talk/", L""); return result; }
extern "C" void* __fastcall DefDir(Wide* result) { NewWide(result, L"defs/", L""); return result; }
extern "C" void* __fastcall DiscDir(Wide* result) { NewWide(result, L"dvd/", L""); return result; }
extern "C" void* __fastcall DiskDir(Wide* result) { NewWide(result, L"hd/", L""); return result; }
extern "C" void* __fastcall FullPath(Wide* result, const Wide* path) { NewWide(result, L"C:", W(path)); return result; }
extern "C" void __fastcall SplitPath(const Wide* path, Wide* drive, Wide* directory, Wide* name, Wide* extension)
{
    CHECK(!drive && !directory); wchar_t text[64]; wcscpy(text, W(path)); wchar_t* dot = wcsrchr(text, L'.'); SetWide(extension, dot ? dot : L""); if (dot) *dot = 0; SetWide(name, text);
}
// the texts of a definition are numbers of a table
static const char* const g_texts[] = { "a.lut", "b.lug", "c.wav", "d", "a.h", "b.h", "c.h", "d.h", "lipA", "lipB", "lipC", "lipD" };
extern "C" void* __fastcall GetText(const long* text, void*, Text** result) { NewText(result, g_texts[*text]); return result; }
extern "C" void* __fastcall GetWideText(const long* text, void*, Wide* result) { wchar_t w[64]; mbstowcs(w, g_texts[*text], 64); NewWide(result, w, L""); return result; }
extern "C" void* __fastcall AddText(Text** result, const char* a, Text** b) { char t[120]; strcpy(t, a); strcat(t, (*b)->Chars); NewText(result, t); return result; }
extern "C" void* __fastcall GetManager() { return g_definitions; }
extern "C" void* __fastcall GetSoundDefName(Text** result) { NewText(result, "SPOKEN"); return result; }
extern "C" void** __fastcall FindDefinition(void* manager, void*, void** result, Text** name)
{
    CHECK(manager == g_definitions); LogF("find-%s", (*name)->Chars); *result = 0; if (!strcmp((*name)->Chars, "?")) return result; int k = strcmp((*name)->Chars, "SPOKEN") ? 1 : 0; CHECK(!k || !strcmp((*name)->Chars, "MAIN_SOUND_SETUP")); *result = g_defs[k]; ++At<long>(g_defs[k], 4); return result;
}
extern "C" void __fastcall StartProfile(Text** name, long number) { CHECK(number == 100); LogF("start(%s)", (*name)->Chars); }
extern "C" void __fastcall EndProfile(long number) { CHECK(number == 100); Log("end"); }
extern "C" void __fastcall Progress(Text** text, float part, bool a, bool b) { CHECK(part == -1.0f && !a && !b); LogF("(%s)", (*text)->Chars); }
extern "C" void __fastcall RegisterBank(void* manager, void*, unsigned long id, const Wide* file, const Wide* path, const Wide* symbols, Text** lips) { CHECK(manager == g_manager); LogF("bank %d %S %S %S %s", id, W(file), W(path), W(symbols), (*lips)->Chars); }
extern "C" void __fastcall RegisterAtmos(void* manager, void*, unsigned long id, const Wide* file, const Wide* path) { CHECK(manager == g_manager); LogF("atmos %d %S %S", id, W(file), W(path)); }
extern "C" void* __fastcall GetBank(void* manager, void*, long id) { CHECK(manager == g_manager); g_bank.ID = id; return &g_bank; }
static void __fastcall SetLocation(Bank* bank, void*, const Wide* location) { LogF("place %d %S", bank->ID, W(location)); }
#pragma comment(linker, "/alternatename:?GetPDefFromInstantiationName@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@ABVCCharString@@@Z=@FindDefinition@16")
#pragma comment(linker, "/alternatename:?RegisterAtmosSoundBank@CASoundManager@@QAEXKABVCWideString@@0@Z=@RegisterAtmos@20")
#pragma comment(linker, "/alternatename:??H@YI?AVCWideString@@ABV0@PBG@Z=@AddWideText@12")
#pragma comment(linker, "/alternatename:?GetPSoundBank@CASoundManager@@QBEPAVCASoundBank@@J@Z=@GetBank@12")
#pragma comment(linker, "/alternatename:?GetHDSoundDir@NResourceDirectoryNames@@YI?AVCWideString@@XZ=@DiskDir@4")
#pragma comment(linker, "/alternatename:?GetDVDSoundDir@NResourceDirectoryNames@@YI?AVCWideString@@XZ=@DiscDir@4")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=@CopyWide@12")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@PBDABV0@@Z=@AddText@12")
#pragma comment(linker, "/alternatename:?EndProfile@NProfileTimer@@YIXJ@Z=@EndProfile@4")
#pragma comment(linker, "/alternatename:?RegisterSoundBank@CASoundManager@@QAEXKABVCWideString@@00ABVCCharString@@@Z=@RegisterBank@28")
#pragma comment(linker, "/alternatename:??BCDefString@@QBE?AVCCharString@@XZ=@GetText@12")
#pragma comment(linker, "/alternatename:?GetDefDir@NResourceDirectoryNames@@YI?AVCWideString@@XZ=@DefDir@4")
#pragma comment(linker, "/alternatename:?ConvertPathToFullPath@CAFile@@SI?AVCWideString@@ABV2@@Z=@FullPath@8")
#pragma comment(linker, "/alternatename:?GetDVDDialogueDir@NResourceDirectoryNames@@YI?AVCWideString@@XZ=@DialogueDir@4")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@FreeWide@4")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=@AssignWide@12")
#pragma comment(linker, "/alternatename:??H@YI?AVCWideString@@ABV0@0@Z=@AddWide@12")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@PBG@Z=@AssignWideText@12")
#pragma comment(linker, "/alternatename:?SplitPath@CAFile@@SIXABVCWideString@@PAV2@111@Z=@SplitPath@20")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=@MakeWide@4")
#pragma comment(linker, "/alternatename:?ToWideString@CDefString@@QBE?AVCWideString@@XZ=@GetWideText@12")
#pragma comment(linker, "/alternatename:?DisplayProgress@NProgressDisplay@@YIXABVCCharString@@M_N1@Z=@Progress@16")
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@GetManager@0")
#pragma comment(linker, "/alternatename:?GetSoundDefName@NLocalisation@@YI?AVCCharString@@XZ=@GetSoundDefName@4")
#pragma comment(linker, "/alternatename:?StartProfile@NProfileTimer@@YIXABVCCharString@@J@Z=@StartProfile@8")
#pragma comment(linker, "/alternatename:?PSoundManager@@3PAVCASoundManager@@A=_g_soundManager")
struct Entry { unsigned long ID; long File, Symbols, Lips; bool Disc; char Pad[3]; }; struct Atmos { unsigned long ID; long File; };
static Entry g_entries[2][5]; static Atmos g_atmos[5]; static const int g_counts[4] = { 0, 1, 2, 5 };
template<class E> static void SetList(void* def, int offset, E* first, int count) { At<E*>(def, offset) = first; At<E*>(def, offset + 4) = first + count; At<E*>(def, offset + 8) = first + count + 1; }
class CCharString; template<class T> class CDefPointer; class CDefinitionManager { public: template<class T> bool GetDef(const CCharString& name, CDefPointer<const T>* out) const; };
class CSoundDef; static void Lookup()                                            // the row's own copy of GetDef<CSoundDef>(name, out), with an empty handle, one of another definition, one of the same
{
    for (int i = 0; i < 12; ++i) {
        SetDefinitions(i & 1); bool known = (i & 2) != 0; int kind = (i >> 2) % 3; char* before = kind == 0 ? 0 : kind == 1 ? g_defs[2] : g_defs[0]; if (before) ++At<long>(before, 4); void* out = before; Text* name; NewText(&name, known ? "SPOKEN" : "?");
        CHECK(((CDefinitionManager*)g_definitions)->GetDef(*(const CCharString*)&name, (CDefPointer<const CSoundDef>*)&out) == known); CHECK(out == (known ? g_defs[0] : before)); EXPECT(known ? kind == 1 && !g_others ? "find-SPOKEN gone2 " : "find-SPOKEN " : "find-? ");
        if (out) --At<long>(out, 4); CHECK(DefinitionsFree()); FreeString(&name);
    }
}
int main()
{
    Lookup();
    int i, k; for (i = 0; i < 8; ++i) g_bankTable[i] = (void*)Wrong; g_bankTable[3] = (void*)SetLocation; g_bank.Table = g_bankTable;
    memset(g_self, 0x55, sizeof g_self); g_soundManager = 0; Function(g_self); EXPECT(""); CHECK(At<void*>(g_self, 0x10) == 0 && At<int>(g_self, 0x14) == 0x55555555);
    g_soundManager = g_manager;
    for (k = 0; k < 256; ++k) {
        int spoken = g_counts[k & 3], sounds = g_counts[k >> 2 & 3], atmos = g_counts[k >> 4 & 3], first = k >> 6 & 3; SetDefinitions(k % 3 ? 0 : 2);
        for (i = 0; i < 10; ++i) { Entry& e = g_entries[i / 5][i % 5]; e.ID = 10 + i; int f = (first + i) & 3; e.File = f; e.Symbols = 4 + f; e.Lips = 8 + (f + 1) % 4; e.Disc = (k + i & 1) != 0; }
        for (i = 0; i < 5; ++i) { g_atmos[i].ID = 30 + i; g_atmos[i].File = (first + i) & 3; }
        SetList(g_defs[0], 0x3C, g_entries[0], spoken); SetList(g_defs[1], 0x3C, g_entries[1], sounds); SetList(g_defs[1], 0x48, g_atmos, atmos); SetList(g_defs[0], 0x48, g_atmos, 3); At<void*>(g_self, 0x10) = g_self;
        g_want[0] = 0; Want("start(Lut register) find-SPOKEN");
        for (i = 0; i < spoken; ++i) { Entry& e = g_entries[0][i]; const char* f = g_texts[e.File]; Want("(Init Localised Sound Bank Entries) (Registering Localised Sound Bank) bank %d %s C:talk/%s C:defs/%s %s", e.ID, e.File ? f : "a.lug", f, g_texts[e.Symbols], g_texts[e.Lips]); }
        Want("end find-MAIN_SOUND_SETUP");
        for (i = 0; i < sounds; ++i) {
            Entry& e = g_entries[1][i]; const char* f = g_texts[e.File]; static const char* const file[4] = { "a.lug", "b.lug", "c.wav", "d" }; static const char* const data[4] = { "a.lut", "b.met", "c.wav", "d" };
            Want("(Init Sound Bank Entries) start(Normal lug register %s) (Registering Sound Bank) bank %d %s C:%s/%s C:defs/%s %s", f, e.ID, file[e.File], e.Disc ? "dvd" : "hd", data[e.File], g_texts[e.Symbols], g_texts[e.Lips]);
            if (e.File == 1) Want("place %d hd/b.lug", e.ID); Want("end");
        }
        for (i = 0; i < atmos; ++i) { int f = g_atmos[i].File; char n = (char)('a' + f); Want("(Registering Atmos Sound Bank) start(Atmos lug register %s) atmos %d %c.met C:hd/%c.met place %d hd/%c.lug end", g_texts[f], g_atmos[i].ID, n, n, g_atmos[i].ID, n); }
        if (!g_others) Want("gone1 gone0");
        g_bank.ID = 0; Function(g_self); EXPECT(g_want); CHECK(At<void*>(g_self, 0x10) == &g_bank && g_bank.ID == 1); CHECK(DefinitionsFree() && g_strings == 0 && g_wides == 0);
    }
    printf(g_fails ? "00417a58_TEST FAIL\n" : "00417a58_TEST PASS\n");
    return g_fails ? 1 : 0;
}
