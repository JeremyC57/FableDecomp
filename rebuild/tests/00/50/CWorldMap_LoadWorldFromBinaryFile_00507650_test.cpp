// Behaviour test for 0x00507650, CWorldMap::LoadWorldFromBinaryFile: the maps and the regions of the file; new regions come from the vector's own fill at the end (with empty regions), regions too many are erased; every map is placed and given to the engine. Runs the row's object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(const void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned int g_random = 1;
static int Random(int n) { g_random = g_random * 1103515245u + 12345u; return (int)((g_random >> 12) % (unsigned int)n); }
static char g_heap[0x40000]; static unsigned int g_top; static int g_on, g_mallocs, g_frees, g_refuse;      // the heap of the function: every block filled, every block given back once; g_refuse: how many requests go through before one is refused (-1: none)
extern "C" void* __cdecl malloc(unsigned int size) { if (g_on && g_refuse >= 0 && g_refuse-- == 0) return 0; char* p = g_heap + g_top + 8; g_top += (size + 23) & ~7u; if (g_top > sizeof g_heap) exit(3); *(unsigned int*)(p - 8) = 0x600D; *(unsigned int*)(p - 4) = size; memset(p, 0x5B, size + 8); if (g_on) ++g_mallocs; return p; }
extern "C" void __cdecl free(void* p) { if (!g_on || !p) return; CHECK(((unsigned int*)p)[-2] == 0x600D); ((unsigned int*)p)[-2] = 0xDEAD; ++g_frees; }
static unsigned int SizeOf(const void* p) { return p && ((unsigned int*)p)[-2] == 0x600D ? ((unsigned int*)p)[-1] : 0; }      // the size of a block that is in use
static bool EndIsClean(const void* p) { return At<unsigned int>(p, SizeOf(p)) == 0x5B5B5B5B; }
void* __cdecl operator new(unsigned int size) { return malloc(size); }
void __cdecl operator delete(void* p) { free(p); }
static unsigned int g_bottom; static void FreshHeap() { if (!g_bottom) g_bottom = g_top + 0x4000; g_top = g_bottom; g_mallocs = g_frees = 0; g_refuse = -1; g_on = 1; }
static void HeapIsEmpty() { g_on = 0; CHECK(g_mallocs == g_frees); }
struct Vec { char* First; char* Last; char* End; };
// CCharString / CWideString: four bytes; the stand-ins count the strings that live and refuse a dead one
struct Str { const char* Text; }; static int g_strings; static const char* const GONE = (const char*)0xDEAD0003;
extern "C" void* __fastcall StrEmpty(Str* s) { s->Text = ""; ++g_strings; return s; }
extern "C" void* __fastcall StrCopy(Str* s, void*, const Str* x) { CHECK(x->Text != GONE); s->Text = x->Text; ++g_strings; return s; }
extern "C" void* __fastcall StrMake(Str* s, void*, const char* text, long) { s->Text = text; ++g_strings; return s; }
extern "C" void __fastcall StrDtor(Str* s) { CHECK(s->Text != GONE && s->Text != (const char*)0x5B5B5B5B); s->Text = GONE; --g_strings; }
extern "C" void* __fastcall StrSet(Str* s, void*, const Str* x) { CHECK(s->Text != GONE && x->Text != GONE && s->Text != (const char*)0x5B5B5B5B); s->Text = x->Text; return s; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@StrEmpty@4")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StrDtor@4")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@StrDtor@4")
static const char* const g_text[6] = { "", "a", "bb", "ccc", "dddd", "eeeee" };
// a member container that owns one block: the stand-ins of its copy constructor, assignment and destructor give every container a block of its own, as Fable.exe's do
static int g_owners; static char* const LOST = (char*)0xDEAD0005;
static void Fill(Vec* v, int value) { int n = value % 4; v->First = n ? (char*)malloc(4 * n) : 0; v->Last = v->End = v->First + 4 * n; for (int i = 0; i < n; ++i) At<int>(v->First, 4 * i) = value + i; ++g_owners; }
static int ValueOf(const Vec* v) { int n = (v->Last - v->First) / 4; for (int i = 1; i < n; ++i) CHECK(At<int>(v->First, 4 * i) == At<int>(v->First, 0) + i); return n ? At<int>(v->First, 0) : 0; }
static void Empty(Vec* v) { CHECK(v->First != LOST && v->First != (char*)0x5B5B5B5B); if (v->First) { CHECK(SizeOf(v->First) == (unsigned)(v->Last - v->First)); free(v->First); } v->First = LOST; }
extern "C" void* __fastcall OwnerCopy(Vec* v, void*, const Vec* x) { CHECK(x->First != LOST); Fill(v, ValueOf(x)); return v; }
extern "C" void* __fastcall OwnerSet(Vec* v, void*, const Vec* x) { if (v != x) { int value = ValueOf(x); Empty(v); Fill(v, value); --g_owners; } return v; }
extern "C" void __fastcall OwnerEnd(Vec* v) { Empty(v); --g_owners; }
static int Some() { int v = Random(1000); return v % 4 ? v : 0; }
// CRegion: 0x58 bytes, two lists of maps at +0 and +0xC, a tree at +0x38 (three owners here), a number in between at +0x28
struct Region { Vec Maps, Seen; char Names[0x10]; int Number; char More[0xC]; Vec Exits; char Rest[0x14]; };
static int g_ends; static Region* g_raw;
static void Make(Region* r, int value) { memset(r, 0x5B, sizeof *r); Fill(&r->Maps, value); Fill(&r->Seen, value ? value + 4 : 0); Fill(&r->Exits, value ? value + 8 : 0); r->Number = value; }
static bool Is(const Region* r, int value) { return r->Number == value && ValueOf(&r->Maps) == value && ValueOf(&r->Seen) == (value ? value + 4 : 0) && ValueOf(&r->Exits) == (value ? value + 8 : 0); }
extern "C" void* __fastcall RegionCopy(Region* r, void*, const Region* x) { Make(r, x->Number); return r; }
extern "C" void* __fastcall RegionSet(Region* r, void*, const Region* x) { OwnerSet(&r->Maps, 0, &x->Maps); OwnerSet(&r->Seen, 0, &x->Seen); OwnerSet(&r->Exits, 0, &x->Exits); r->Number = x->Number; return r; }
extern "C" void __fastcall RegionEnd(Region* r) { OwnerEnd(&r->Maps); OwnerEnd(&r->Seen); OwnerEnd(&r->Exits); ++g_ends; }
#pragma comment(linker, "/alternatename:??1CRegion@@QAE@XZ=@RegionEnd@4")
static void Change(Region* r) { Vec* v[3] = { &r->Maps, &r->Seen, &r->Exits }; for (int i = 0; i < 3; ++i) if (v[i]->First && v[i]->First != LOST) memset(v[i]->First, 0x22, v[i]->Last - v[i]->First); }
// CDiskFileWin32: 24 bytes of which +0xC is the length and +0x18 the name; the class table of the row's object is not used by these calls
static int g_files; static const void* g_file_name; static long g_length;
extern "C" void* __fastcall FileOpen(char* self, void*, const Str* name, int access, unsigned long flags) { CHECK(access == 1 && flags == 2); ++g_files; g_file_name = name->Text; At<long>(self, 0xC) = g_length; StrCopy((Str*)(self + 0x18), 0, name); return self; }
extern "C" void __fastcall FileClose(char*) { --g_files; }
extern "C" void __fastcall BaseEnd(void*) { }
#pragma comment(linker, "/alternatename:??0CDiskFileWin32@@QAE@ABVCWideString@@W4FileAccessType@@K@Z=@FileOpen@20")
#pragma comment(linker, "/alternatename:?Close@CDiskFileWin32@@UAEXXZ=@FileClose@4")
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=@BaseEnd@4")
extern "C" void __cdecl NeverCalled() { printf("a function ran that no path of this test reaches\n"); exit(2); }       // class table entries and the like: the names only have to exist
#pragma comment(linker, "/alternatename:?Clone@CDiskFileWin32@@UBEPAVCAFile@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetAlignment@CAFile@@UBEJXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetFileInformation@CDiskFileWin32@@UAE?AVCFileInformation@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetPathname@CDiskFileWin32@@UBE?AVCWideString@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetPosition@CDiskFileWin32@@UBEJXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?IsIOFinished@CAFile@@UBE_NXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?IsOpen@CDiskFileWin32@@UBE_NXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?MovePosition@CDiskFileWin32@@UAEXJ@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?Open@CDiskFileWin32@@UAEXABVCWideString@@W4FileAccessType@@K@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?SetLength@CDiskFileWin32@@UAEXJ@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?SetPosition@CDiskFileWin32@@UAEXJ@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?Write@CDiskFileWin32@@UAEXPBXJPAVCASuspendableProcess@@@Z=_NeverCalled")
struct Stream { void* Table; __int64 Position; const char* Next; char Gap[4]; int Left; char Rest[8]; }; struct Info { int Count; void (__fastcall *Delete)(void*); void* Object; }; static char g_world[0x60]; static int g_file[64], g_file_ints, g_rest, g_streams, g_overflows; static char* g_buffer;
extern "C" void __fastcall ReadFile(char* file, void*, char* to, long n, void* process) { CHECK(!process && SizeOf(to) == (unsigned)n && n == g_length + 1); for (int i = 0; i < n; ++i) CHECK(!to[i]); memcpy(to, g_file, g_length); g_buffer = to; }
#pragma comment(linker, "/alternatename:?Read@CDiskFileWin32@@UAEXPAXJPAVCASuspendableProcess@@@Z=@ReadFile@20")
extern "C" void* __fastcall StreamMake(char* s, void*, const void* from, unsigned long n) { CHECK(from == g_buffer && n == (unsigned)g_length + 1); ++g_streams; At<int>(s, 4) = 0; At<int>(s, 8) = 0; At<const void*>(s, 0xC) = from; At<int>(s, 0x14) = n; return s; }
#pragma comment(linker, "/alternatename:??0CMemoryDataInputStream@@QAE@PBXK@Z=@StreamMake@16")
extern "C" void __fastcall StreamEnd(char*) { --g_streams; CHECK(SizeOf(g_buffer) != 0); }
#pragma comment(linker, "/alternatename:??1CDataStream@@UAE@XZ=@StreamEnd@4")
extern "C" void __fastcall ReadRest(char*, void*, int* to, long n) { CHECK(n == 4); ++g_overflows; *to = g_rest; }
#pragma comment(linker, "/alternatename:?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z=@ReadRest@16")
static int Next(char* s) { CHECK(At<int>(s, 4) == (int)(At<const char*>(s, 0xC) - g_buffer)); int v = *At<const int*>(s, 0xC); At<int>(s, 4) += 4; At<int>(s, 0xC) += 4; At<int>(s, 0x14) -= 4; return v; }
static Vec& Maps() { return At<Vec>(g_world, 0x20); } static Vec& Regions() { return At<Vec>(g_world, 0x2C); }
extern "C" void __fastcall ClearMap(char* m) { At<int>(m, 0) = 0; }
#pragma comment(linker, "/alternatename:?Clear@CMapInfo@@QAEXXZ=@ClearMap@4")
extern "C" void __fastcall ResizeMaps(Vec* v, void*, unsigned int n, const void*) { CHECK(v == &Maps()); free(v->First); v->First = (char*)malloc(0x48 * n); memset(v->First, 0, 0x48 * n); v->Last = v->End = v->First + 0x48 * n; }
#pragma comment(linker, "/alternatename:?resize@?$vector@VCMapInfo@@V?$allocator@VCMapInfo@@@std@@@std@@QAEXIABVCMapInfo@@@Z=@ResizeMaps@16")
extern "C" void __fastcall LoadMap(char* m, void*, char* s) { At<int>(m, 0) = Next(s); }
#pragma comment(linker, "/alternatename:?LoadBinary@CMapInfo@@QAEXAAVCDataInputStream@@@Z=@LoadMap@12")
extern "C" void* __fastcall RegionNew(Region* r) { Make(r, 0); return r; }
#pragma comment(linker, "/alternatename:??0CRegion@@QAE@XZ=@RegionNew@4")
extern "C" void __fastcall LoadRegion(Region* r, void*, char* s) { RegionEnd(r); Make(r, Next(s)); }
#pragma comment(linker, "/alternatename:?LoadBinary@CRegion@@QAEXAAVCDataInputStream@@@Z=@LoadRegion@12")
static int g_fills, g_erases; extern "C" void __fastcall FillInsert(Vec* v, void*, char* place, unsigned int n, const Region* x) { ++g_fills; CHECK(v == &Regions() && place == v->Last && Is(x, 0) && (char*)x != place); int old = v->Last - v->First; char* d = (char*)malloc(old + n * sizeof(Region)); memcpy(d, v->First, old); for (unsigned i = 0; i < n; ++i) RegionCopy((Region*)(d + old) + i, 0, x); free(v->First); v->First = d; v->Last = v->End = d + old + n * sizeof(Region); }
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@VCRegion@@V?$allocator@VCRegion@@@std@@@std@@QAEXPAVCRegion@@IABV3@@Z=@FillInsert@20")
extern "C" char* __fastcall Erase(Vec* v, void*, char* first, char* last) { ++g_erases; CHECK(v == &Regions() && first >= v->First && first <= last && last == v->Last); for (char* p = first; p != last; p += sizeof(Region)) RegionEnd((Region*)p); v->Last = first; return first; }
#pragma comment(linker, "/alternatename:?erase@?$vector@VCRegion@@V?$allocator@VCRegion@@@std@@@std@@QAEPAVCRegion@@PAV3@0@Z=@Erase@16")
static int g_placed, g_engine_maps; extern "C" void __fastcall Place(void* world, void*, const char* box, long m) { CHECK(world == g_world && box == Maps().First + 0x48 * m && m == ++g_placed && g_engine_maps == m - 1); }
#pragma comment(linker, "/alternatename:?SetMapPlacement@CWorldMap@@IAEXABVC2DBoxI@@J@Z=@Place@16")
extern "C" void* g_engine[2]; void* g_engine[2]; extern "C" void __fastcall AddMap(void* engine, void*, long m) { CHECK(engine == g_engine[0] && SizeOf(engine) == 0x14 && m == ++g_engine_maps && g_placed == m); }
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingleton@VCEngineManager@@@@0V?$CCountedPointer@VCEngineManager@@@@A=_g_engine")
#pragma comment(linker, "/alternatename:?AddMap@CEngineManager@@QAEXJ@Z=@AddMap@12")
extern "C" void __fastcall EndEngine(char* engine) { int* list = At<int*>(engine, 4); CHECK(SizeOf(list) == 12 && list[0] == (int)list && list[1] == (int)list); free(list); }
#pragma comment(linker, "/alternatename:??1CEngineManager@@UAE@XZ=@EndEngine@4")
extern "C" void __fastcall Function(void* self, void*, Str* name);
#pragma comment(linker, "/alternatename:@Function@12=?LoadWorldFromBinaryFile@CWorldMap@@QAEXAAVCWideString@@@Z")
int main()
{
    CHECK(sizeof(Region) == 0x58); int grown = 0, shrunk = 0;
    for (int turn = 0; turn < 1500; ++turn) {
        Str name; FreshHeap(); g_strings = g_owners = g_streams = g_overflows = g_fills = g_erases = g_placed = g_engine_maps = g_files = 0; StrMake(&name, 0, g_text[3], 0); memset(g_world, 0, sizeof g_world); g_engine[0] = g_engine[1] = 0;
        int old = Random(6), maps = Random(8), regions = Random(9), i, n = 0, key[10]; Vec& v = Regions(); v.First = old ? (char*)malloc(old * sizeof(Region)) : 0; v.Last = v.End = v.First + old * sizeof(Region); for (i = 0; i < old; ++i) Make((Region*)v.First + i, key[i] = Some()); for (i = old; i < 10; ++i) key[i] = 0;
        g_file[n++] = maps; for (i = 1; i < maps; ++i) g_file[n++] = 500 + i; bool rest = regions < 2 && Random(2); if (rest) g_rest = regions; else { g_file[n++] = regions; for (i = 1; i < regions; ++i) g_file[n++] = key[i] = Some(); } g_length = 4 * n;
        Function(g_world, 0, &name); CHECK(g_streams == 0 && g_files == 0 && g_strings == 1 && g_file_name == g_text[3] && g_overflows == rest); CHECK(g_fills == (regions >= old) && g_erases == (regions < old)); grown += regions > old; shrunk += regions < old;
        CHECK((v.Last - v.First) / (int)sizeof(Region) == regions && g_owners == 3 * regions); if (g_fails) return 1; for (i = 0; i < regions; ++i) { CHECK(Is((Region*)v.First + i, key[i])); RegionEnd((Region*)v.First + i); } for (i = 1; i < maps; ++i) CHECK(At<int>(Maps().First, 0x48 * i) == 500 + i);
        int want = maps > 1 ? maps - 1 : 0; CHECK(g_placed == want && g_engine_maps == want && (g_engine[0] != 0) == (want > 0)); if (want) { Info* info = (Info*)g_engine[1]; CHECK(SizeOf(info) == 12 && info->Count == 1 && info->Object == g_engine[0]); info->Delete(info->Object); CHECK(SizeOf(g_engine[0]) == 0); free(info); } free(v.First); free(Maps().First); HeapIsEmpty();
    }
    CHECK(grown > 300 && shrunk > 300);
    printf(g_fails ? "00507650_TEST FAIL\n" : "00507650_TEST PASS\n");
    return g_fails ? 1 : 0;
}
