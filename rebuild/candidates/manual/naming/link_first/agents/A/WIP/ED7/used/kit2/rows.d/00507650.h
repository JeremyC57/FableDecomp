//T CWorldMap::LoadWorldFromBinaryFile: the maps and the regions of the file; new regions come from the vector's own fill at the end (with empty regions), regions too many are erased; every map is placed and given to the engine
//P heap string owner region file
struct Stream { void* Table; __int64 Position; const char* Next; char Gap[4]; int Left; char Rest[8]; }; struct Info { int Count; void (__fastcall *Delete)(void*); void* Object; }; static char g_world[0x60]; static int g_file[64], g_file_ints, g_rest, g_streams, g_overflows; static char* g_buffer;
extern "C" void __fastcall ReadFile(char* file, void*, char* to, long n, void* process) { CHECK(!process && SizeOf(to) == (unsigned)n && n == g_length + 1); for (int i = 0; i < n; ++i) CHECK(!to[i]); memcpy(to, g_file, g_length); g_buffer = to; }
//A 0099a960 ReadFile 20
extern "C" void* __fastcall StreamMake(char* s, void*, const void* from, unsigned long n) { CHECK(from == g_buffer && n == (unsigned)g_length + 1); ++g_streams; At<int>(s, 4) = 0; At<int>(s, 8) = 0; At<const void*>(s, 0xC) = from; At<int>(s, 0x14) = n; return s; }
//A 00994930 StreamMake 16
extern "C" void __fastcall StreamEnd(char*) { --g_streams; CHECK(SizeOf(g_buffer) != 0); }
//A 00993b10 StreamEnd 4
extern "C" void __fastcall ReadRest(char*, void*, int* to, long n) { CHECK(n == 4); ++g_overflows; *to = g_rest; }
//A 00993ca0 ReadRest 16
static int Next(char* s) { CHECK(At<int>(s, 4) == (int)(At<const char*>(s, 0xC) - g_buffer)); int v = *At<const int*>(s, 0xC); At<int>(s, 4) += 4; At<int>(s, 0xC) += 4; At<int>(s, 0x14) -= 4; return v; }
static Vec& Maps() { return At<Vec>(g_world, 0x20); } static Vec& Regions() { return At<Vec>(g_world, 0x2C); }
extern "C" void __fastcall ClearMap(char* m) { At<int>(m, 0) = 0; }
//A 004fdde0 ClearMap 4
extern "C" void __fastcall ResizeMaps(Vec* v, void*, unsigned int n, const void*) { CHECK(v == &Maps()); free(v->First); v->First = (char*)malloc(0x48 * n); memset(v->First, 0, 0x48 * n); v->Last = v->End = v->First + 0x48 * n; }
//A 0051b770 ResizeMaps 16
extern "C" void __fastcall LoadMap(char* m, void*, char* s) { At<int>(m, 0) = Next(s); }
//A 004fb4f0 LoadMap 12
extern "C" void* __fastcall RegionNew(Region* r) { Make(r, 0); return r; }
//A 006bc410 RegionNew 4
extern "C" void __fastcall LoadRegion(Region* r, void*, char* s) { RegionEnd(r); Make(r, Next(s)); }
//A 006bc510 LoadRegion 12
static int g_fills, g_erases; extern "C" void __fastcall FillInsert(Vec* v, void*, char* place, unsigned int n, const Region* x) { ++g_fills; CHECK(v == &Regions() && place == v->Last && Is(x, 0) && (char*)x != place); int old = v->Last - v->First; char* d = (char*)malloc(old + n * sizeof(Region)); memcpy(d, v->First, old); for (unsigned i = 0; i < n; ++i) RegionCopy((Region*)(d + old) + i, 0, x); free(v->First); v->First = d; v->Last = v->End = d + old + n * sizeof(Region); }
//A 0051d0a0 FillInsert 20
extern "C" char* __fastcall Erase(Vec* v, void*, char* first, char* last) { ++g_erases; CHECK(v == &Regions() && first >= v->First && first <= last && last == v->Last); for (char* p = first; p != last; p += sizeof(Region)) RegionEnd((Region*)p); v->Last = first; return first; }
//A 0051cc80 Erase 16
static int g_placed, g_engine_maps; extern "C" void __fastcall Place(void* world, void*, const char* box, long m) { CHECK(world == g_world && box == Maps().First + 0x48 * m && m == ++g_placed && g_engine_maps == m - 1); }
//A 004fc9c0 Place 16
extern "C" void* g_engine[2]; void* g_engine[2]; extern "C" void __fastcall AddMap(void* engine, void*, long m) { CHECK(engine == g_engine[0] && SizeOf(engine) == 0x14 && m == ++g_engine_maps && g_placed == m); }
//A 013ba854 _g_engine
//A 006403a0 AddMap 12
extern "C" void __fastcall EndEngine(char* engine) { int* list = At<int*>(engine, 4); CHECK(SizeOf(list) == 12 && list[0] == (int)list && list[1] == (int)list); free(list); }
//A 00437040 EndEngine 4
extern "C" void __fastcall Function(void* self, void*, Str* name);
//OWN 12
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
