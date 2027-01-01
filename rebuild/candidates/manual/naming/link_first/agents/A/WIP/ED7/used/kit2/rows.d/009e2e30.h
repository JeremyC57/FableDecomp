//T CFontManager::CFontManager: makes two font banks and two symbol maps behind counted pointers whose deleters run the object's own virtual destructor, and eight vertex buffers
//P heap
struct Info { int Count; void (__fastcall *Delete)(void*); void* Object; }; struct Str { void* Data; };
static char g_log[40]; static int g_calls; static void Log(char c) { if (g_calls < 39) g_log[g_calls] = c; ++g_calls; }
static void* g_bank[2]; static void* g_map[2]; static int g_maps; static Str* g_names[2]; static int g_ended[4];
static void EndObject(void* p, int flags, unsigned int size, int kind) { CHECK(flags == 1 && SizeOf(p) == size); ++g_ended[kind]; free(p); }
extern "C" void __fastcall EndFont(void* p, void*, int flags) { EndObject(p, flags, 0x130, 0); } extern "C" void __fastcall EndStream(void* p, void*, int flags) { EndObject(p, flags, 0x190, 1); } extern "C" void __fastcall EndMap(void* p, void*, int flags) { EndObject(p, flags, 0x24, 2); }
extern "C" void __fastcall OpenBank(void* bank, void*, Str* name, long flags) { int i = bank == g_bank[1]; CHECK(bank == g_bank[i] && name == g_names[i] && flags == 0x48); Log(i ? 'P' : 'O'); }
static void* g_font_table[2], *g_stream_table[2], *g_map_table[2];
extern "C" void* __fastcall NewFont(void** p) { p[0] = g_font_table; Log('F'); return g_bank[0] = p; } extern "C" void* __fastcall NewStream(void** p) { p[0] = g_stream_table; Log('S'); return g_bank[1] = p; }
extern "C" void* __fastcall NewMap(void** p) { p[0] = g_map_table; Log('M'); if (g_maps < 2) g_map[g_maps++] = p; return p; }
extern "C" void __fastcall ReadMap(void* bank, void*, void* map, int b) { int i = bank == g_bank[1]; CHECK(bank == g_bank[i] && map == g_map[i] && !(b & 0xFF)); Log('C'); }
extern "C" void __fastcall InitStream(void* bank, void*, void* map) { CHECK(bank == g_bank[1] && map == g_map[1]); Log('I'); }
//A 00a63630 NewFont 4
//A 00a5f290 NewStream 4
//A 009e5200 NewMap 4
//A 009cc530 ReadMap 16
//A 00a5ef50 InitStream 12
static int g_bases, g_buffers; extern "C" void* __fastcall BaseNew(void* p) { ++g_bases; return p; }
//A 0099a2f0 BaseNew 4
extern "C" void __fastcall Resize(Vec* v, void*, unsigned int n, void* const* value) { CHECK(n == 8 && *value == 0 && !v->First); v->First = (char*)malloc(32); memset(v->First, 0, 32); v->Last = v->End = v->First + 32; }
//A 009e3580 Resize 16
extern "C" bool __fastcall InitBuffer(void* b, void*, int type, int vertices, int stride, unsigned long usage, int pool) { CHECK(SizeOf(b) == 0x34 && type == 0x144 && vertices == 0x12C && stride == 0x1C && usage == 8 && pool == 1); ++g_buffers; return true; }
//A 00a63150 InitBuffer 28
extern "C" void* __fastcall Function(void* self, void*, Str* fonts, Str* stream);
//OWN 16
int main()
{
    g_font_table[0] = (void*)EndFont; g_stream_table[0] = (void*)EndStream; g_map_table[0] = (void*)EndMap; g_font_table[1] = g_stream_table[1] = (void*)OpenBank;
    for (int turn = 0; turn < 36; ++turn) {
        char self[0x40]; int data[2][3] = { { 0, turn % 3 == 1, 0 }, { 0, turn / 3 % 3 == 1, 0 } }, i; Str a = { turn % 3 ? data[0] : 0 }, b = { turn / 3 % 3 ? data[1] : 0 }; g_names[0] = &a; g_names[1] = &b;      // no text, a text without letters, a text
        bool first = turn % 3 == 1, second = turn / 3 % 3 == 1; FreshHeap(); memset(self, 0x5B, sizeof self); memset(g_log, 0, sizeof g_log); g_calls = g_maps = g_bases = g_buffers = 0; memset(g_ended, 0, sizeof g_ended);
        CHECK(Function(self, 0, &a, &b) == self); CHECK(!strcmp(g_log, first ? second ? "FMOCSMPCI" : "FMOCSM" : second ? "FMSMPCI" : "FMSM")); CHECK(g_bases == 9 && g_buffers == 8);
        static const int at[4] = { 0x4, 0xC, 0x14, 0x1C }; void* want[4] = { g_bank[0], g_bank[1], g_map[0], g_map[1] };
        for (i = 0; i < 4; ++i) { Info* info = At<Info*>(self, at[i] + 4); CHECK(At<void*>(self, at[i]) == want[i] && SizeOf(info) == 12 && info->Count == 1 && info->Object == want[i]); int kind = i < 2 ? i : 2, before = g_ended[kind]; info->Delete(0); CHECK(g_ended[kind] == before); info->Delete(info->Object); CHECK(g_ended[kind] == before + 1 && SizeOf(want[i]) == 0); free(info); }
        Vec* v = &At<Vec>(self, 0x24); for (i = 0; i < 8; ++i) free(At<void*>(v->First, 4 * i)); free(v->First); CHECK(At<int>(self, 0x30) == 0 && At<int>(self, 0x34) == 0 && self[0x38] == 1); HeapIsEmpty();
    }
