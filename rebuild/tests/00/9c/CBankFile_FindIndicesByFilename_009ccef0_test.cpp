// Behaviour test for 0x009CCEF0 CBankFile::FindIndicesByFilename(path, type, exclude) const, linked with the row's own object: the indices of the entries
// between the two bounds of the lower-case file name, by type, and with `exclude` only those with a '[' in the symbol or an UNASSIGNED one.
#pragma comment(linker, "/alternatename:@Row@24=?FindIndicesByFilename@CBankFile@@QBE?AV?$CArray@K@@ABVCCharString@@J_N@Z")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringText@16")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@StringCopy@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringEnd@8")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_g_nullChar")
#pragma comment(linker, "/alternatename:?ConvertPathToFilename@CBankFile@@ABE?AVCCharString@@ABV2@@Z=@ToFile@16")
#pragma comment(linker, "/alternatename:?GetAsLowerCase@CCharString@@QBE?AV1@XZ=@Lower@12")
#pragma comment(linker, "/alternatename:?_M_lower_bound@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@K@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@K@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@K@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@K@std@@@2@ABVCCharString@@@Z=@First@12")
#pragma comment(linker, "/alternatename:?_M_upper_bound@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@K@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@K@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@K@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@K@std@@@2@ABVCCharString@@@Z=@After@12")
#pragma comment(linker, "/alternatename:??ACPackedUIntArray@@QBEKK@Z=@Packed@12")
#pragma comment(linker, "/alternatename:?FindCharPos@CCharString@@QBEJD@Z=@FindChar@12")
// Never called here: the rest of what the object names.
#pragma comment(linker, "/alternatename:??YCCharString@@QAEABV0@ABV0@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SplitPath@CAFile@@SIXABVCCharString@@PAV2@111@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=_Unexpected")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct SNode; 
#pragma pack(push, 1)
struct SText { const char* Chars; unsigned long Length; unsigned long Room; unsigned char Fast; long Refs; };   // CCharStringData, 17 bytes
#pragma pack(pop)
struct SPair { SText* Key; long Value; };                                   // pair<const CCharString, long>
struct SNode { bool Black; SNode* Parent; SNode* Left; SNode* Right; SPair Item; };   // colour +0, parent +4, left +8, right +0x0c, value +0x10
struct STree { SNode* Header; unsigned long Count; long Less; };
static int g_line = 0;
#define NEED(x) if (!(x)) { if (!g_line) g_line = __LINE__; }
extern "C" void __cdecl Unexpected() { printf("FAIL a call that is not expected\n"); exit(1); }
static void Text(SText& t, const char* chars) { t.Chars = chars; t.Length = (unsigned long)strlen(chars); t.Refs = 1; }
static void Put(SNode& n, bool black, SNode* parent, SNode* left, SNode* right) { n.Black = black; n.Parent = parent; n.Left = left; n.Right = right; }
static int Done(const char* pass) { if (g_line) { printf("FAIL line %d\n", g_line); return 1; } printf("%s\n", pass); return 0; }
static char g_log[4000]; static int g_live = 0;                             // the order of the calls, and the strings that are alive
static void Log(const char* what) { if (strlen(g_log) + strlen(what) < sizeof(g_log) - 2) strcat(g_log, what); }
static SText g_pool[400]; static int g_used = 0;
static SText* Make(const char* chars) { SText* t = &g_pool[g_used < 399 ? g_used++ : 399]; Text(*t, chars); return t; }
extern "C" SText** __fastcall StringNew(SText** self, int) { ++g_live; *self = 0; return self; }                                  // 0x0099E4B0
extern "C" SText** __fastcall StringText(SText** self, int, const char* chars, long length) { NEED(length == -1); ++g_live; *self = Make(chars); return self; }   // 0x0099EBF0
extern "C" SText** __fastcall StringCopy(SText** self, int, SText* const* other) { ++g_live; *self = *other; return self; }       // 0x0099EC30
extern "C" SText** __fastcall StringAssign(SText** self, int, SText* const* other) { *self = *other; return self; }               // 0x0099EFB0
extern "C" void __fastcall StringEnd(SText** self, int) { --g_live; *self = 0; }                                                 // 0x0099EAE0
static const char* Chars(SText* t) { return t ? t->Chars : "(none)"; }
static void Expect(const char* log, int line) { if (strcmp(g_log, log) != 0 && !g_line) { printf("log %s\nnot %s\n", g_log, log); g_line = line; } if (g_live != 0 && !g_line) { printf("live %d\n", g_live); g_line = line; } g_log[0] = 0; g_live = 0; }
struct SFiles { long Checks; long InfoSize; char* Info; SText** Names; signed char Count; };          // CBankFileEntryUpdateData: Filenames +0x0C
#pragma pack(push, 1)
struct SRun { unsigned long Offset; unsigned long Size; unsigned char Type; bool Valid; char Pad[2]; };
struct SBank { void* Slots; long Size; SText** Names; SText** NamesEnd; char Pad10[0x10]; SRun* Runs; char Pad24[8]; SFiles** Files; char Pad30[0x28]; void* Packed; void* PackedStart; char Pad60[0x64]; STree Tree; };
#pragma pack(pop)                                                            // symbols +0x08, run-time data +0x20, files +0x2C, packed types +0x58, tree +0xC4
extern "C" { char g_nullChar[2] = { 0, 'q' }; }
static SBank g_bank; static SNode* g_first; static SNode* g_after; static const char* g_path; static int g_bounds, g_packs;
extern "C" SText** __fastcall ToFile(SBank* self, int, SText** result, SText* const* path) { NEED(self == &g_bank); g_path = Chars(*path); ++g_live; *result = Make("File.Ext"); return result; }   // 0x009CBE10
extern "C" SText** __fastcall Lower(SText* const* self, int, SText** result) { NEED(strcmp(Chars(*self), "File.Ext") == 0); ++g_live; *result = Make("file.ext"); return result; }   // 0x0099ED10
extern "C" SNode* __fastcall First(STree* self, int, SText* const* key) { NEED(self == &g_bank.Tree && strcmp(Chars(*key), "file.ext") == 0); ++g_bounds; return g_first; }           // 0x0042AD34
extern "C" SNode* __fastcall After(STree* self, int, SText* const* key) { NEED(self == &g_bank.Tree && strcmp(Chars(*key), "file.ext") == 0); ++g_bounds; return g_after; }           // 0x009D2B50
extern "C" unsigned long __fastcall Packed(void** self, int, unsigned long i) { NEED(self == &g_bank.Packed); ++g_packs; return 100 + i; }                                         // 0x00A629F0
extern "C" long __fastcall FindChar(SText* const* self, int, char c) { const char* p = strchr(Chars(*self), c); return p ? (long)(p - Chars(*self)) : -1; }                        // 0x0099E5A0
static SNode g_header; static SNode n[7]; static SText* g_names[12]; static SRun g_runs[12];
static void Bank(const long* index)                                          // seven entries in the order of the tree: n[0] .. n[6]
{
    Put(n[3], true, &g_header, &n[1], &n[5]); Put(n[1], true, &n[3], &n[0], &n[2]); Put(n[5], true, &n[3], &n[4], &n[6]);
    Put(n[0], false, &n[1], 0, 0); Put(n[2], false, &n[1], 0, 0); Put(n[4], false, &n[5], 0, 0); Put(n[6], false, &n[5], 0, 0); Put(g_header, false, &n[3], &n[0], &n[6]);
    for (int i = 0; i < 7; ++i) n[i].Item.Value = index[i];
    g_bank.Tree.Header = &g_header; g_bank.Tree.Count = 7; g_bank.Names = g_names; g_bank.NamesEnd = g_names + 12; g_bank.Runs = g_runs;
    for (int k = 0; k < 12; ++k) { g_names[k] = Make("PLAIN"); g_runs[k].Offset = 5; g_runs[k].Size = 6; g_runs[k].Type = (unsigned char)(k % 3 + 1); }
}
struct SArray { long* First; long* Last; long* End; };
extern "C" SArray* __fastcall Row(SBank* self, int, SArray* result, SText* const* path, long type, bool exclude);
static bool Is(long type, bool exclude, const char* want)
{
    SText* path = Make("Dir/File.Ext"); SArray got = { (long*)1, (long*)2, (long*)3 }; g_live = g_bounds = g_packs = 0; char b[200] = "", c[20];
    if (Row(&g_bank, 0, &got, &path, type, exclude) != &got || g_live != 0 || g_bounds != 2 || strcmp(g_path, "Dir/File.Ext") != 0) return false;
    for (long* p = got.First; p != got.Last; ++p) { sprintf(c, "%ld ", *p); strcat(b, c); }
    if (strcmp(b, want) != 0) printf("got %s\nnot %s\n", b, want);
    return got.End == got.Last && strcmp(b, want) == 0;
}
int main()
{
    static const long index[7] = { 3, 8, 5, 11, 2, 4, 9 }; Bank(index);
    g_first = &n[0]; g_after = &g_header; NEED(Is(-1, false, "3 8 5 11 2 4 9 "));
    g_first = &n[1]; g_after = &n[5];     NEED(Is(-1, false, "8 5 11 2 "));
    g_first = &n[2]; g_after = &n[2];     NEED(Is(-1, false, ""));
    g_first = &n[0]; g_after = &g_header; NEED(Is(1, false, "3 9 ") && g_packs == 0); NEED(Is(3, false, "8 5 11 2 ")); NEED(Is(7, false, ""));   // type = index % 3 + 1
    g_names[8] = Make("A[1]"); g_names[5] = Make("UNASSIGNED_5"); g_names[2] = Make("X_UNASSIGNED"); g_names[4] = 0; g_names[9] = Make("[");
    NEED(Is(-1, true, "8 5 9 ")); NEED(Is(3, true, "8 5 ")); NEED(Is(-1, false, "3 8 5 11 2 4 9 "));
    g_bank.PackedStart = g_runs; NEED(Is(107, false, "8 ") && g_packs == 7); g_bank.PackedStart = 0;   // the packed types, counted from index 1
    g_bank.NamesEnd = g_bank.Names; NEED(Is(-1, true, "")); NEED(Is(-1, false, "3 8 5 11 2 4 9 "));     // no symbols: "(Unknown)" for all
    return Done("009ccef0_TEST PASS");
}
