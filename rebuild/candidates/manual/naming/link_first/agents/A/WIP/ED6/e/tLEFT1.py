"""tLEFT1.py : tests of C_ONE_LEFT1. Rows whose text was written by hand run on the row's own object; callees that a row does not reach are bound to Never(). Writes w/LEFT1/rebuild/tests/.."""
import sys,os,glob
src=open(os.environ['S']+'/keep/ED6/e/t12A.py').read(); exec(src[:src.index("for a in ('006ddcd0'")].replace("P='w/12A'","P='w/LEFT1'"))
CRT=('___CxxFrameHandler','__except_list','__fltused','_free','_malloc','_memmove','_puts','_abort','??2@YAPAXI@Z','??3@YAXPAX@Z')
WANT='#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\\n", __LINE__, #x); } } while (0)\nstatic int g_bad;\n'
ATT='template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }\n'
NEVER='extern "C" void __cdecl Never() { printf("a function that this row does not call\\n"); exit(1); }\n'
def leaf(a): return next(l.split()[2] for l in open(glob.glob(P+'/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0],encoding='latin1') if l.startswith('// Leaf:'))
def END(a): return '    printf(g_bad ? "%s_TEST FAIL\\n" : "%s\\n");\n    return g_bad ? 1 : 0;\n}\n'%(a,ent[a]['PassPattern'])
N_=[]
def T(a,name,say,row,OWN,body,tmpl=(),inc=False,pre=''):
    if a in ('0044a070','007a3bc0','006b6560','00cd27b4','00cd2c1e'): return          # left the part
    U=[s for s in undefined(P+'/on/obj/%s.obj'%a) if s not in CRT and '?A0x' not in s]; O={}; used=set()
    for s in U:
        m=[k for k in OWN if s==k or k[-1]=='*' and s.startswith(k[:-1])]
        if m: assert len(m)==1,(a,s,m); O[s]=OWN[m[0]]; used.add(m[0])
        elif any(s.startswith(t) for t in tmpl): continue      # a function template: /alternatename does not bind it, the test defines the instance
        elif s.startswith('??_G') and s==leaf(a): continue
        else: assert '??$' not in s,(a,s); O[s]='_Never'
    assert used==set(OWN),(a,set(OWN)-used)
    L=['#pragma comment(linker, "/alternatename:%s=%s")'%(s,O[s]) for s in sorted(O)]+(['#pragma comment(linker, "/alternatename:%s=%s")'%(row,leaf(a))] if row else [])
    write(a,'// Behaviour test for 0x%s %s: %s. %s\n'%(a.upper(),name,'includes the source of the row' if inc else "links the row's object",say)+pre+'#include <stdio.h>\n#include <stdlib.h>\n#include <string.h>\n'+('#include "%s.cpp"\n'%a if inc else '')+'\n'.join(L)+'\n'+WANT+ATT+(NEVER if '_Never' in O.values() or 'Never' in body else '')+body+END(a)); N_.append(a)
HEAP='''struct Block { char* at; size_t size; bool live; };                   // malloc and free of this program: every block is written down, a wrong free is counted
static Block g_blocks[4096]; static int g_count, g_wrong; static double g_room[32768], g_first[65536]; static size_t g_used, g_firstUsed; static bool g_on;
extern "C" void* __cdecl malloc(size_t size)
{
    if (!g_on) { char* p = (char*)g_first + g_firstUsed; g_firstUsed += (size + 15) & ~15u; return p; }   // the C library's own, before the first NewHeap
    char* at = (char*)g_room + g_used; g_used += (size + 31) & ~15u; memset(at, 0xCD, size);
    Block b = { at, size, true }; g_blocks[g_count++] = b; return at;
}
extern "C" void __cdecl free(void* p)
{
    if (!p || !g_on) return;
    for (int i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) { g_blocks[i].live = false; memset(p, 0xDD, g_blocks[i].size); return; }
    ++g_wrong;
}
static int Live() { int n = 0; for (int i = 0; i < g_count; ++i) n += g_blocks[i].live; return n; }
static void NewHeap() { if (!g_on) setvbuf(stdout, 0, _IONBF, 0); g_on = true; g_count = g_wrong = 0; g_used = 0; }
'''
# ---- the profile manager's display modes
T('00406880','CUserProfileManager::GetDisplayModes','The display modes of the same manager, at +0x80.','@Row@4',{},'''extern "C" const void* __fastcall Row(const void* self);
int main()
{
    static char managers[3][0x200];
    for (int i = 0; i < 3; ++i) { memset(managers[i], 0x11 * i, 0x200); WANT(Row(managers[i]) == managers[i] + 0x80); }
''')
# ---- the text of a symbol (a static function)
T('0041cfb2','GetTextBySymbol','The text bank of the game comes first, then that of the frontend; an empty text counts as not found; without any the symbol itself is the text. Only the result stays alive.',None,
 {'?PMainGameComponent@CMainGameComponent@@1PAV1@A':'_g_main','?m_pNewFrontendGameComponent@CNewFrontendGameComponent@@0PAV1@A':'_g_front','?CreateFromCharString@CWideString@@SI*':'@Create@8','??0CWideString@@QAE@ABV0@@Z':'@Copy@12','??1CWideString@@QAE@XZ':'@Drop@4',
  '??9CWideString@@QBE_NABV0@@Z':'@Differs@12','?GetTextBySymbol@CDataBank@NGameText@@*':'@Find@16','?NullString@CWideString@@2V1@A':'_g_null'},'''extern "C" { const char* g_null = "null"; void* g_main; void* g_front; }
static char g_mainData[0x40], g_frontData[0x80]; static long g_mainBank, g_frontBank; static const char* g_symbol = "symbol"; static const char *g_mainText, *g_frontText; static int g_live, g_askedMain, g_askedFront, g_made;
extern "C" void* __fastcall Create(const char** out, const void* symbol) { WANT(symbol == &g_symbol); *out = "made"; ++g_live; ++g_made; return out; }
extern "C" void* __fastcall Copy(const char** self, int, const char* const* other) { WANT(strcmp(*other, "gone") != 0); *self = *other; ++g_live; return self; }
extern "C" void __fastcall Drop(const char** self) { *self = "gone"; --g_live; }
extern "C" bool __fastcall Differs(const char* const* self, int, const char* const* other) { WANT(other == &g_null); return strcmp(*self, *other) != 0; }
extern "C" void* __fastcall Find(const void* bank, int, const char** out, const void* symbol)
{
    WANT(symbol == &g_symbol && (bank == &g_mainBank || bank == &g_frontBank)); bool main = bank == &g_mainBank; ++(main ? g_askedMain : g_askedFront); *out = main ? g_mainText : g_frontText; ++g_live; return out;
}
int main()
{
    typedef void* (__stdcall *Function)(const char** out, const void* symbol); Function row = (Function)GetTextBySymbol;
    At<void*>(g_mainData, 0x14) = &g_mainBank; At<void*>(g_frontData, 0x60) = &g_frontBank;
    for (int i = 0; i < 16; ++i) {
        bool main = (i & 1) != 0, front = (i & 2) != 0, mainHas = (i & 4) != 0, frontHas = (i & 8) != 0; g_main = main ? g_mainData : 0; g_front = front ? g_frontData : 0; g_mainText = mainHas ? "main text" : "null"; g_frontText = frontHas ? "front text" : "null";
        g_live = g_askedMain = g_askedFront = g_made = 0; const char* out = "unset"; const char* want = main && mainHas ? "main text" : front && frontHas ? "front text" : "made"; bool first = main && mainHas;
        WANT(row(&out, &g_symbol) == &out); WANT(strcmp(out, want) == 0); WANT(g_live == 1); WANT(g_askedMain == main && g_askedFront == (front && !first) && g_made == (strcmp(want, "made") == 0));
    }
''',inc=True)
# ---- houses by their free places
HOUSE='''struct Definition { void* const* Table; long References; char pad[0x3C]; long LiveSpaces; };                 // CSimBuildingDef: +0x44
class CThingBuilding { public: Definition* Sim; }; class CIsHouseLargerThan { public: unsigned char none; };
static void __fastcall Deleted(Definition*) { WANT(!"a definition is deleted"); }
static void* const g_table[2] = { (void*)Deleted, (void*)Deleted }; static Definition g_definitions[16]; static CThingBuilding g_houses[16]; static int g_asked;
extern "C" void* __fastcall Peek(const CThingBuilding* self, int, Definition** out) { ++g_asked; *out = self->Sim; if (self->Sim) ++self->Sim->References; return out; }
static bool Larger(const CThingBuilding* a, const CThingBuilding* b) { return a->Sim && b->Sim && a->Sim->LiveSpaces > b->Sim->LiveSpaces; }
static unsigned long g_seed = 77; static int Random(int n) { g_seed = g_seed * 0x343FD + 0x269EC3; return (int)((g_seed >> 16) % n); }
static void Houses(int missing)                                    // missing: one of so many houses has no definition (0: none)
{
    for (int i = 0; i < 16; ++i) { g_definitions[i].Table = g_table; g_definitions[i].References = 3; g_definitions[i].LiveSpaces = Random(6) - 1; g_houses[i].Sim = missing && Random(missing) == 0 ? 0 : g_definitions + i; }
}
static void Same() { for (int i = 0; i < 16; ++i) WANT(g_definitions[i].References == 3); }
'''
PEEK={'?PeekPSimDefinition@CThingBuilding@@QBE*':'@Peek@12'}
T('005154c0','__unguarded_insertion_sort_aux of the houses, larger ones first','Each house goes before the smaller ones; the largest stands in front of the range.','@Sort@16',PEEK,HOUSE+'''extern "C" void __fastcall Sort(CThingBuilding** first, CThingBuilding** last, CThingBuilding**, unsigned long compare);
int main()
{
    for (int round = 0; round < 400; ++round) {
        Houses(0); CThingBuilding *list[18], *want[18]; int i, k, start = 1 + Random(3), n = start + Random(13); g_definitions[0].LiveSpaces = 99; for (i = 0; i < 16; ++i) list[i] = want[i] = g_houses + i;
        for (i = start; i < n; ++i) { CThingBuilding* house = want[i]; for (k = i; Larger(house, want[k - 1]); --k) want[k] = want[k - 1]; want[k] = house; }
        g_asked = 0; Sort(list + start, list + n, 0, 0xCCCCCCCC); WANT(memcmp(list, want, 16 * sizeof list[0]) == 0); WANT(n == start || g_asked >= 4 * (n - start)); Same();
    }
''')
T('00517500','__insertion_sort of the houses, larger ones first','A house larger than the first moves the whole sorted part up; any other goes to __unguarded_linear_insert.','@Sort@12',PEEK,HOUSE+'''static int g_inserted;
namespace std {
template<class I, class T, class C> void __fastcall __unguarded_linear_insert(I last, T value, C compare);
template<> void __fastcall __unguarded_linear_insert(CThingBuilding** last, CThingBuilding* value, CIsHouseLargerThan) { ++g_inserted; WANT(*last == value); while (Larger(value, last[-1])) { last[0] = last[-1]; --last; } *last = value; }
}
extern "C" void __fastcall Sort(CThingBuilding** first, CThingBuilding** last, unsigned long compare);
int main()
{
    for (int round = 0; round < 600; ++round) {
        Houses(round % 3 ? 0 : 5); CThingBuilding *list[16], *want[16]; int i, k, n = Random(14), other = 0; for (i = 0; i < 16; ++i) list[i] = want[i] = g_houses + i;
        for (i = 1; i < n; ++i) { CThingBuilding* house = want[i]; if (Larger(house, want[0])) k = 0; else { ++other; for (k = i; Larger(house, want[k - 1]); --k) ; } memmove(want + k + 1, want + k, (i - k) * sizeof want[0]); want[k] = house; }
        g_inserted = 0; Sort(list, list + n, 0xCCCCCCCC); WANT(memcmp(list, want, sizeof list) == 0); WANT(g_inserted == other); Same();
    }
''',tmpl=('??$',))
T('0051acf0','__partial_sort of the houses, larger ones first','The heap functions are defined here: the smallest house stands first, and a larger one of the rest takes its place. At the end the largest houses stand in front in their order.','@Sort@20',PEEK,HOUSE+'''static CThingBuilding **g_first, **g_middle; static int g_made, g_changed, g_sorted;
static void Order(CThingBuilding** first, int n, bool largerFirst) { for (int i = 1; i < n; ++i) for (int k = i; k && (largerFirst ? Larger(first[k], first[k - 1]) : Larger(first[k - 1], first[k])); --k) { CThingBuilding* h = first[k]; first[k] = first[k - 1]; first[k - 1] = h; } }
namespace std {
template<class I, class D, class T, class C> void __fastcall __adjust_heap(I first, D hole, D end, T value, C compare); template<class I, class C, class T, class D> void __fastcall __make_heap(I first, I last, C compare, T*, D*);
template<class I, class C> void __fastcall sort_heap(I first, I last, C compare);
template<> void __fastcall __adjust_heap(CThingBuilding** first, int hole, int end, CThingBuilding* value, CIsHouseLargerThan) { ++g_changed; WANT(g_made == 1 && !g_sorted && first == g_first && hole == 0 && end == g_middle - g_first); first[0] = value; Order(first, end, false); }
template<> void __fastcall __make_heap(CThingBuilding** first, CThingBuilding** last, CIsHouseLargerThan, CThingBuilding**, int*) { ++g_made; WANT(first == g_first && last == g_middle && !g_changed); Order(first, (int)(last - first), false); }
template<> void __fastcall sort_heap(CThingBuilding** first, CThingBuilding** last, CIsHouseLargerThan) { ++g_sorted; WANT(first == g_first && last == g_middle); Order(first, (int)(last - first), true); }
}
extern "C" void __fastcall Sort(CThingBuilding** first, CThingBuilding** middle, CThingBuilding** last, CThingBuilding**, unsigned long compare);
int main()
{
    for (int round = 0; round < 600; ++round) {
        Houses(0); CThingBuilding *list[16], *want[16]; int i, n = 2 + Random(14), m = 1 + Random(n); for (i = 0; i < 16; ++i) list[i] = want[i] = g_houses + i; Order(want, n, true);
        g_first = list; g_middle = list + m; g_made = g_changed = g_sorted = 0; Sort(list, list + m, list + n, 0, 0xCCCCCCCC); WANT(g_made == 1 && g_sorted == 1); Same();
        for (i = 0; i < m; ++i) WANT(list[i]->Sim->LiveSpaces == want[i]->Sim->LiveSpaces);
        unsigned long seen = 0; for (i = 0; i < 16; ++i) { WANT(i < n || list[i] == g_houses + i); seen |= 1ul << (list[i] - g_houses); } WANT(seen == 0xFFFF);
    }
''',tmpl=('??$',))
# ---- suit parts
T('005bb4e6','vector<EClothingSuitPart>::_M_insert_overflow','The new block has room for the old number plus the larger of it and the count; the old block is freed.','@Row@28',{},HEAP+'''struct Vector { long *first, *last, *end; };
extern "C" void __fastcall Row(Vector* self, int, long* place, const long* value, const void* tag, unsigned int count, unsigned long atEnd);
int main()
{
    for (int size = 0; size < 6; ++size) for (int at = 0; at <= size; ++at) for (int count = 1; count < 9; ++count) for (int end = 0; end < 2; ++end) {
        if (end && at != size) continue;
        NewHeap(); Vector v; long value = -7, i; v.first = size ? (long*)malloc(4 * size) : 0; v.last = v.end = v.first + size; for (i = 0; i < size; ++i) v.first[i] = 100 + i; long* old = v.first;
        Row(&v, 0, v.first + at, &value, 0, count, end); int room = size + (size > count ? size : count), now = end ? size + count : size + count;
        WANT(v.end - v.first == room && v.last - v.first == now && v.first != old && Live() == 1 && !g_wrong); for (i = 0; i < now; ++i) WANT(v.first[i] == (i < at ? 100 + i : i < at + count ? -7 : 100 + i - count));
    }
''')
# ---- camera
CAM='''static char g_manager[0x200], g_thing[0x100], g_definition[0x40]; static char* g_observed; static int g_played; static const char* g_sound;
extern "C" void* __fastcall Item(const void* self) { WANT(self == g_manager + 0x100); return g_observed; }
namespace { void __fastcall PlayCameraSoundThroughObservedThing(const CThing* thing, const CCameraManagerDef& def, const CCharString& sound) { ++g_played; WANT((const void*)thing == g_observed && (const void*)&def == g_definition); g_sound = *(const char* const*)&sound; } }
'''
T('00698b20','CGameCameraManager::PlayCameraSoundThroughObservedThing','The sound goes to the function of the file with the observed thing (may be none) and the definition at +0x134.','@Row@12',{'?GetPItem@*':'@Item@4'},CAM+'''extern "C" void __fastcall Row(const void* self, int, const void* name);
int main()
{
    const char* sound = "CLICK"; At<void*>(g_manager, 0x134) = g_definition;
    for (int i = 0; i < 2; ++i) { g_observed = i ? g_thing : 0; g_played = 0; g_sound = 0; Row(g_manager, 0, &sound); WANT(g_played == 1 && g_sound == sound); }
''',inc=True)
T('00698b50','CGameCameraManager::PushUpManualCameraList','With a living observed thing, no pending module and no unfinished one, the list goes one camera back and prepares its mode; at the start of the list only the error sound comes.','@Row@4',
 {'?GetPItem@*':'@Item@4','??1CCharString@@QAE@XZ':'@Drop@4','??0CCharString@@QAE@PBDJ@Z':'@Make@16','?PreparePendingMode@*':'@Prepare@12'},CAM+'''static int g_strings, g_prepared; struct Mode { void* table; long references; }; static Mode g_modes[4];
extern "C" void* __fastcall Make(const char** self, int, const char* text, long length) { WANT(length == -1); *self = text; ++g_strings; return self; }
extern "C" void __fastcall Drop(const char** self) { *self = "gone"; --g_strings; }
extern "C" void __fastcall Prepare(void* self, int, Mode* mode) { WANT(self == g_manager && !g_played); g_prepared = (int)(mode - g_modes) + 1; WANT(mode->references == 2); --mode->references; }
static bool g_finished; static bool __fastcall Finished(void*) { return g_finished; }
extern "C" void __fastcall Row(void* self);
int main()
{
    static void* table[4] = { (void*)Never, (void*)Never, (void*)Finished, (void*)Never }; static void* module = table; static Mode* list[4]; int i, at, thing, pending, current;
    for (thing = 0; thing < 3; ++thing) for (pending = 0; pending < 2; ++pending) for (current = 0; current < 3; ++current) for (at = 0; at < 4; ++at) {
        memset(g_manager, 0x5A, sizeof g_manager); for (i = 0; i < 4; ++i) { g_modes[i].references = 1; list[i] = g_modes + i; }
        g_observed = thing ? g_thing : 0; g_thing[0x91] = (char)(thing == 2 ? 0xFF : 0xFE); At<void*>(g_manager, 0xDC) = pending ? &module : 0; At<void*>(g_manager, 0xD4) = current ? &module : 0; g_finished = current == 2;
        At<Mode**>(g_manager, 0x108) = list; At<Mode**>(g_manager, 0x10C) = list + 4; At<Mode**>(g_manager, 0x114) = list + at; At<void*>(g_manager, 0x134) = g_definition;
        g_played = g_prepared = g_strings = 0; g_sound = ""; Row(g_manager); bool runs = thing == 1 && !pending && current != 1;
        WANT(g_manager[0x12D] == 0 && g_manager[0x12C] == 1 && g_strings == 0 && g_played == runs); WANT(!runs || strcmp(g_sound, at ? "CAMERA_LIST_PUSH_UP" : "CAMERA_LIST_PUSH_ERROR") == 0);
        WANT(g_prepared == (runs ? at : 0) && At<Mode**>(g_manager, 0x114) == list + (runs && at ? at - 1 : at)); for (i = 0; i < 4; ++i) WANT(g_modes[i].references == 1);
    }
''',inc=True)
T('0070c0d0','CAnimateThing::GetMeshBank','The mesh bank (+0x3C) of the world (+0x24) of the game.','@Row@4',{'?PMainGameComponent@CMainGameComponent@@1PAV1@A':'_g_main'},'''extern "C" { void* g_main; } extern "C" void* __fastcall Row(const void* self);
int main()
{
    static char games[2][0x40], worlds[2][0x60], banks[2], self[0x40]; int i;
    for (i = 0; i < 2; ++i) { At<void*>(games[i], 0x24) = worlds[i]; At<void*>(worlds[i], 0x3C) = banks + i; }
    for (i = 0; i < 2; ++i) { g_main = games[i]; WANT(Row(self) == banks + i); WANT(Row(0) == banks + i); }
''')
# ---- kraken
PTR='''struct Pointer { const void* Table; void* Item; }; static int g_pointers;
extern "C" void* __fastcall NewPointer(Pointer* self) { self->Table = 0; self->Item = 0; ++g_pointers; return self; }
extern "C" void __fastcall EndPointer(Pointer* self) { WANT(self->Table != 0); self->Item = 0; --g_pointers; }
'''
T('007fba20','CTCKraken::AddStrikeExplosion','The explosion goes to the end of the list at +0x30; its driver then hears of the kraken and of every living tentacle (+0x44), in this order.','@Row@12',
 {'??1CBaseIntelligentPointer@@UAE@XZ':'@EndPointer@4','??0CBaseIntelligentPointer@@QAE@XZ':'@NewPointer@4','?GetPItem@*':'@Get@4','?SetPItem@*':'@Set@12','?SetThingAsImmune@CTCDExplosion@@*':'@Immune@12'},HEAP+PTR+'''struct Node { Node *Next, *Previous; Pointer Thing; };
extern "C" void* __fastcall Get(const Pointer* self) { return self->Item; }
extern "C" void __fastcall Set(Pointer* self, int, void* item) { WANT(self->Table != 0); self->Item = item; }
static char g_driver[4], g_kraken[0x60], g_owner[0x100], g_explosion[0x100], g_things[5][0x100]; static const void* g_immune[8]; static int g_count2;
extern "C" void __fastcall Immune(void* self, int, void* thing) { WANT(self == g_driver && g_count2 < 8); g_immune[g_count2++] = thing; }
extern "C" void __fastcall Row(void* self, int, void* explosion);
int main()
{
    for (int tentacles = 0; tentacles < 6; ++tentacles) for (int mask = 0; mask < 1 << 2 * tentacles; mask += tentacles > 3 ? 7 : 1) for (int before = 0; before < 2; ++before) {       // per tentacle: 0 living, 1 dead, 2 and 3 no thing
        NewHeap(); Node list, limbs, old, limb[5]; int i, n = 1; const void* want[8] = { g_owner }; memset(g_kraken, 0x33, sizeof g_kraken); At<void*>(g_kraken, 4) = g_owner; At<Node*>(g_kraken, 0x30) = &list; At<Node*>(g_kraken, 0x44) = &limbs;
        list.Next = list.Previous = before ? &old : &list; old.Next = old.Previous = &list; limbs.Next = limbs.Previous = &limbs; memset(g_explosion, 0, 0x100); g_explosion[0x28] = 2; At<void*>(g_explosion, 0x5C) = g_driver;
        for (i = 0; i < tentacles; ++i) { int kind = mask >> 2 * i & 3; g_things[i][0x91] = (char)(kind == 1 ? 0xFF : 0xFE); limb[i].Thing.Table = &limb; limb[i].Thing.Item = kind < 2 ? g_things[i] : 0; limb[i].Previous = limbs.Previous; limb[i].Next = &limbs; limbs.Previous->Next = limb + i; limbs.Previous = limb + i; if (!kind) want[n++] = g_things[i]; }
        g_pointers = g_count2 = 0; Row(g_kraken, 0, g_explosion); Node* node = list.Previous;
        WANT(node != &old && node != &list && node->Next == &list && node->Previous == (before ? &old : &list) && node->Previous->Next == node && node->Thing.Item == g_explosion && node->Thing.Table != 0);
        WANT(Live() == 1 && g_blocks[0].size == 16 && g_pointers == 1 && g_count2 == n && memcmp(g_immune, want, n * sizeof want[0]) == 0);
    }
''')
TREE='''static void* FindNode(const void* map, const char* name);
class CCharString { public: const char* Text; };
namespace std {
template <class A, class B> struct pair { A first; B second; }; template <class T> struct _Rb_tree_node; template <class T> struct _Select1st; template <class T> struct less; template <class T> class allocator;
template <class K, class V, class S, class C, class A> class _Rb_tree { template <class K2> _Rb_tree_node<V>* _M_find(const K2&) const; };
typedef pair<const CCharString, long> TEntry; typedef _Rb_tree<CCharString, TEntry, _Select1st<TEntry>, less<CCharString>, allocator<TEntry> > TTree;
template <> template <> _Rb_tree_node<TEntry>* TTree::_M_find<CCharString>(const CCharString& name) const { return (_Rb_tree_node<TEntry>*)FindNode(this, name.Text); }
}
'''
# ---- map of the region
T('00829d20','CMiniMapDisplay::IsThingAsPosBeingDrawn','The courtyard maps part at the height 51, the two maps of Headsman\'s Hill at y 4740; a thing at the edge itself belongs to the lower courtyard and to the south.','@Row@12',{},TREE+'''static void* FindNode(const void*, const char*) { Never(); return 0; }
extern "C" bool __fastcall Row(const void* self, int, const float* position);
int main()
{
    static const float heights[5] = { 0.0f, 50.9999f, 51.0f, 51.0001f, 300.0f }, ys[5] = { -5.0f, 4739.99f, 4740.0f, 4740.01f, 9000.0f }; static char self[0x50]; int flags, z, y, k;
    for (flags = 0; flags < 16; ++flags) for (z = 0; z < 5; ++z) for (y = 0; y < 5; ++y) {
        for (k = 0; k < 4; ++k) self[0x40 + k] = (char)(flags >> k & 1); float position[3] = { 51.5f, ys[y], heights[z] }; bool upper = z > 2, north = y > 2;
        WANT(Row(self, 0, position) == !(self[0x40] && upper || self[0x41] && !upper || self[0x42] && !north || self[0x43] && north));
    }
''',tmpl=('??$',),pre='')
MAP={'?PMainGameComponent@CMainGameComponent@@1PAV1@A':'_g_main','?DrawMarkers@*':'@Markers@24','??0CEnginePrimitive2DSprite@@*':'@Sprite@76','?GFToScreen@*':'@Screen@8','??1CCharString@@QAE@XZ':'@Drop@4','??0CCharString@@QAE@PBDJ@Z':'@Make@16','?GetPos@CThing@@*':'@Place@4',
 '?PeekGuiDef@*':'@GuiDef@0','?GetPControlledCreature@*':'@Hero@4','?GetMainPlayer@*':'@Player@4'}
T('0082be60','CMiniMapDisplay::DrawMap','Nothing without a living hero or a graphic. The courtyard map changes with the hero\'s height 51 and takes the other graphic, the map of Headsman\'s Hill changes with his y 4740; then one sprite and the markers.','@Row@24',MAP,TREE+"""extern "C" { void* g_main; }
static char g_game[0x40], g_players[4], g_player[4], g_hero[0x100], g_definition[0x980], g_self[0x60], g_info[0x40], g_handle[8], g_box[16]; static void* g_heroNow; static float g_place[3]; static int g_strings, g_sprites, g_sets, g_markers; static const void* g_sprite; static long g_layer, g_graphic, g_front;
static struct { long Links[5]; long Graphic; } g_nodes[2]; static const char* g_asked;
static void* FindNode(const void* map, const char* name) { WANT(map == g_definition + 0x94C && g_strings == 1); g_asked = name; return g_nodes + (strcmp(name, "MINIMAP_PRISONCOURTYARD2") == 0); }
extern "C" void* __fastcall Make(const char** self, int, const char* text, long length) { WANT(length == -1); *self = text; ++g_strings; return self; }
extern "C" void __fastcall Drop(const char** self) { *self = "gone"; --g_strings; }
extern "C" void* __fastcall Player(void* players) { WANT(players == g_players); return g_player; }
extern "C" void* __fastcall Hero(void* player) { WANT(player == g_player); return g_heroNow; }
extern "C" void* __fastcall Place(void* hero) { WANT(hero == g_hero); return g_place; }
extern "C" void* __fastcall GuiDef() { return g_definition; }
extern "C" void* __fastcall Screen(float* out, const void* box) { WANT(box == g_box); for (int i = 0; i < 4; ++i) out[i] = 10.0f + i; return out; }
extern "C" void* __fastcall Sprite(void* self, int, unsigned __int64 id, const float* box, long layer, unsigned long graphic, unsigned long frame, long blend, long interpolation, float a, float b, unsigned long alpha, unsigned long red, unsigned long green, unsigned long blue, unsigned long flags, const float* uv0, const float* uv1)
{
    ++g_sprites; g_sprite = self; g_layer = layer; g_graphic = graphic; WANT(id == 0 && box[0] == 10.0f && box[3] == 13.0f && frame == 0 && blend == 2 && interpolation == 0 && a == 0 && b == 0 && (alpha & 0xff) == 0x66 && (red & 0xff) == 0x80 && (green & 0xff) == 0x80 && (blue & 0xff) == 0x80 && flags == 2);
    WANT(uv0[0] == 0 && uv0[1] == 0 && uv1[0] == 0 && uv1[1] == 0); return self;
}
static void __fastcall Set(void*, int, void* handle, const void* sprite, unsigned long flags) { ++g_sets; WANT(handle == g_handle && sprite == g_sprite && flags == 0xC0 && g_sprites == 1); }
extern "C" void __fastcall Markers(void* self, int, const void* info, const void* box, unsigned long alpha, unsigned long front) { ++g_markers; WANT(self == g_self && info == g_info && box == g_box && (alpha & 0xff) == 0x66 && (front & 0xff) == (unsigned long)g_front && g_sets == 1); }
extern "C" void __fastcall Row(void* self, int, const void* info, const void* box, unsigned long alpha, unsigned long front);
int main()
{
    static void* table[24]; static void* engine = table; int i, hero, graphic, flags, z, y, front; for (i = 0; i < 24; ++i) table[i] = (void*)Never; table[23] = (void*)Set; g_nodes[0].Graphic = 11; g_nodes[1].Graphic = 22;
    static const float heights[4] = { 7.0f, 51.0f, 51.01f, 90.0f }, ys[4] = { 51.5f, 4740.0f, 4740.01f, 6000.0f }; g_main = g_game; At<void*>(g_game, 0x1C) = g_players; At<void*>(g_info, 0x34) = &engine;
    for (hero = 0; hero < 3; ++hero) for (graphic = -1; graphic < 2; ++graphic) for (flags = 0; flags < 16; ++flags) for (z = 0; z < 4; ++z) for (y = 0; y < 4; ++y) for (front = 0; front < 2; ++front) {
        memset(g_self, 0, sizeof g_self); At<void*>(g_self, 4) = g_handle; At<long>(g_self, 0x1C) = graphic * 5; for (i = 0; i < 4; ++i) g_self[0x40 + i] = (char)(flags >> i & 1); g_heroNow = hero ? g_hero : 0; g_hero[0x91] = (char)(hero == 2 ? 0xFF : 0xFE); g_place[0] = 1; g_place[1] = ys[y]; g_place[2] = heights[z];
        g_asked = ""; g_strings = g_sprites = g_sets = g_markers = 0; g_front = front; Row(g_self, 0, g_info, g_box, 0xAAAAAA66, 0xAAAAAA00 | front); bool runs = hero == 1 && graphic == 1, up = z > 1, north = y > 1; int now = flags; long want = 5; const char* asked = "";
        if (runs) { if (flags & 1 && up) { now = now & ~1 | 2; want = 22; asked = "MINIMAP_PRISONCOURTYARD2"; } else if (flags & 2 && !up) { now = now & ~2 | 1; want = 11; asked = "MINIMAP_PRISONCOURTYARD1"; } else if (flags & 4 && !north) now = now & ~4 | 8; else if (flags & 8 && north) now = now & ~8 | 4; }
        WANT(g_sprites == runs && g_sets == runs && g_markers == runs && g_strings == 0 && strcmp(g_asked, asked) == 0); for (i = 0; i < 4; ++i) WANT(g_self[0x40 + i] == (now >> i & 1)); if (runs) WANT(g_graphic == want && At<long>(g_self, 0x1C) == want && g_layer == (front ? 0x44 : 0x47)); else WANT(At<long>(g_self, 0x1C) == graphic * 5);
    }
""",tmpl=('??$',))
# ---- library
LIB={'??1CCharString@@QAE@XZ':'@Drop@4','??0CCharString@@QAE@PBDJ@Z':'@Make@16','?GetObjectWithScriptName@*':'@Object@12','?GetBoundingInfo@*':'@Bounds@16','?AIAction_MoveToPos@*':'@Move@52','?GetPos@CThing@@*':'@Place@4','?AIAction_LookAtPos@*':'@Look@32',
 '??0CCreatureAction_PlayCombatAnimation@@*':'@Play@20','?AIAction_PerformActionAndWait@*':'@Perform@16','??1CCombatActionBase@@UAE@XZ':'@Gone@4'}
T('0092ace0','CAIStateGroup_ApprenticeHero::GoToLibrary','The creature walks to the middle of the library, looks at the point one step before it in its facing direction, then plays the reading animation; each step has to be finished before the next.','@Row@4',LIB,"""static char g_self[0x40], g_brain[0x40], g_creature[4], g_library[0x80]; static void* g_found; static int g_strings, g_step, g_stop, g_actions; static const void* g_action; static float g_place[3] = { 100, 200, 300 }, g_set[6] = { 7, 8, 9, 3, -4, 2 };
extern "C" void* __fastcall Make(const char** self, int, const char* text, long length) { WANT(length == -1); *self = text; ++g_strings; return self; }
extern "C" void __fastcall Drop(const char** self) { *self = "gone"; --g_strings; }
extern "C" void* __fastcall Object(void* self, int, const char* const* name) { WANT(self == g_self && strcmp(*name, "LibraryMarker") == 0); return g_found; }
static void* __fastcall Facing(void* self) { WANT(self == At<void*>(g_library, 0x60) && g_step == 1); return g_set; }
extern "C" void __fastcall Bounds(const void* self, int, float* centre, float* radius) { WANT(self == At<void*>(g_library, 0x60)); centre[0] = 11; centre[1] = 12; centre[2] = 13; *radius = 99; }
extern "C" void* __fastcall Place(const void* self) { WANT(self == g_library); return g_place; }
static bool Near(float a, float b) { return a - b < 1e-4f && b - a < 1e-4f; } struct Vector { float X, Y, Z; };
extern "C" long __fastcall Move(void* self, int, long repeat, Vector to, bool* reached, long movement, unsigned long one, unsigned long two, const void* thing, unsigned long three, float distance)
{ WANT(self == g_self && repeat == 1 && to.X == 11 && to.Y == 12 && to.Z == 13 && reached != 0 && movement == 3 && (one & 0xff) == 1 && (two & 0xff) == 1 && !thing && (three & 0xff) == 1 && distance == 0 && g_step == 0); *reached = true; return ++g_step == g_stop ? 1 : 2; }
extern "C" long __fastcall Look(void* self, int, long repeat, Vector at, long part, float fov) { WANT(self == g_self && repeat == 1 && Near(at.X, 100.6f) && Near(at.Y, 199.2f) && Near(at.Z, 300.4f) && part == 0xb && fov == 0.01f && g_step == 1); return ++g_step == g_stop ? 3 : 2; }
extern "C" void* __fastcall Play(void* self, int, void* creature, const char* const* name, unsigned long flag) { WANT(creature == g_creature && strcmp(*name, "ST_TRAINEE_PERUSE_LIBRARY") == 0 && (flag & 0xff) == 1); ++g_actions; return (void*)(g_action = self); }
extern "C" void __fastcall Gone(void* self) { WANT(self == g_action); --g_actions; }
extern "C" long __fastcall Perform(void* self, int, const void* action, unsigned long flag) { WANT(self == g_self && action == g_action && g_actions == 1 && (flag & 0xff) == 0 && g_step == 2); return ++g_step == g_stop ? 1 : 2; }
extern "C" bool __fastcall Row(void* self);
int main()
{
    static void* table[80]; static void* physics = table; for (int i = 0; i < 80; ++i) table[i] = (void*)Never; table[72] = (void*)Facing; At<void*>(g_self, 4) = g_brain; At<void*>(g_brain, 0x18) = g_creature; At<void*>(g_library, 0x60) = &physics;
    WANT(Row(g_self) && g_step == 0 && g_strings == 0); g_found = g_library;
    for (g_stop = 0; g_stop < 4; ++g_stop) { g_step = 0; WANT(Row(g_self) == (g_stop == 0)); WANT(g_step == (g_stop ? g_stop : 3) && g_strings == 0 && g_actions == 0); }
""")
# ---- counted pointers
T('00a8d8c0','__copy of CCountedPointer<CScopedMemoryHandle>','Each pointer of the range is assigned in turn: the old counter goes down and is ended at 0, the new one goes up; the same counter stays as it is.','@Row@20',{},"""struct Counter { long count; void (__fastcall *end)(void*); void* data; }; struct Pointer { void* data; Counter* counter; };
static int g_ended, g_deleted; static const Counter* g_last; static Counter g_counters[8];
static void __fastcall End(void* data) { ++g_ended; WANT(data == g_counters + ((Counter*)data - g_counters)); g_last = (Counter*)data; }
void __cdecl operator delete(void* p) { ++g_deleted; WANT(p == g_last); }
extern "C" Pointer* __fastcall Row(Pointer* first, Pointer* last, Pointer* out, const void* tag, int*);
int main()
{
    for (int n = 0; n < 4; ++n) for (int mask = 0; mask < 1 << 4 * n; ++mask) {            // per place: source none, 0..2; target none, 0..2
        Pointer from[3], to[4]; long want[8]; int i, ended = 0; for (i = 0; i < 8; ++i) { g_counters[i].count = 0; g_counters[i].end = End; g_counters[i].data = g_counters + i; }
        for (i = 0; i < n; ++i) { int s = mask >> 4 * i & 3, t = mask >> (4 * i + 2) & 3; from[i].counter = s ? g_counters + s : 0; from[i].data = s ? (void*)(s * 16) : 0; to[i].counter = t ? g_counters + 3 + t : 0; if (t == 3) to[i].counter = from[i].counter; to[i].data = (void*)(t == 3 ? 77 : 99); if (from[i].counter) ++from[i].counter->count; if (to[i].counter) ++to[i].counter->count; }
        to[3].counter = (Counter*)5; to[3].data = (void*)6; for (i = 0; i < 8; ++i) want[i] = g_counters[i].count; void* kept[3];
        for (i = 0; i < n; ++i) { Counter *a = from[i].counter, *b = to[i].counter; kept[i] = a == b ? to[i].data : from[i].data; if (a != b) { if (b && --want[b - g_counters] == 0) ++ended; if (a) ++want[a - g_counters]; } }
        g_ended = g_deleted = 0; WANT(Row(from, from + n, to, 0, 0) == to + n); WANT(g_ended == ended && g_deleted == ended && to[3].counter == (Counter*)5 && to[3].data == (void*)6);
        for (i = 0; i < 8; ++i) WANT(g_counters[i].count == want[i]); for (i = 0; i < n; ++i) WANT(to[i].counter == from[i].counter && to[i].data == kept[i]);
    }
""")
# ---- vertex shader input
BASE={'??1CBaseClass@@UAE@XZ':'@EndBase@4'}
T('00ab3b10','CVertexShaderInput::CVertexShaderInput','Base class, class table, then both arrays empty (six words from +4).','@Row@4',{'??0CBaseClass@@QAE@XZ':'@NewBase@4'},"""static int g_made; static const int g_base = 0;
extern "C" void* __fastcall NewBase(void* self) { ++g_made; At<const void*>(self, 0) = &g_base; At<long>(self, 4) = 5; return self; }
extern "C" void* __fastcall Row(void* self);
int main()
{
    long words[9]; memset(words, 0x77, sizeof words); WANT(Row(words) == words && g_made == 1); WANT(words[0] != (long)&g_base && words[0] != 0x77777777); for (int i = 1; i < 7; ++i) WANT(words[i] == 0); WANT(words[7] == 0x77777777 && words[8] == 0x77777777);
""")
T('00ab4690','CVertexShaderInput\'s deleting destructor','The destructor of this class frees the Direct3D declaration, every stream and the block of the streams, then ends the base class; the object itself is freed only with the flag.','@Row@12',BASE,HEAP+"""static int g_deleted, g_bases; static void *g_self, *g_bases_[8];
void __cdecl operator delete(void* p) { WANT(p == g_self); ++g_deleted; }
extern "C" void __fastcall EndBase(void* self) { if (g_bases < 8) g_bases_[g_bases] = self; ++g_bases; }
struct Stream { long Index; void* Table; long *First, *Last, *End; }; struct Input { void* Table; Stream *Streams, *StreamsLast, *StreamsEnd; long *Declaration, *DeclarationLast, *DeclarationEnd; long After; };
extern "C" void* __fastcall Row(void* self, int, unsigned int flags);
int main()
{
    for (int streams = 0; streams < 4; ++streams) for (int declaration = 0; declaration < 2; ++declaration) for (unsigned int flags = 0; flags < 4; ++flags) {
        NewHeap(); Input input; memset(&input, 0x44, sizeof input); g_self = &input; int i; input.Streams = streams ? (Stream*)malloc(20 * streams) : 0; input.StreamsLast = input.StreamsEnd = input.Streams + streams; input.Declaration = declaration ? (long*)malloc(8) : 0;
        Stream* first = input.Streams; for (i = 0; i < streams; ++i) { first[i].Index = i; first[i].First = i == 1 ? 0 : (long*)malloc(12); first[i].Last = first[i].End = first[i].First; }
        g_deleted = g_bases = 0; WANT(Row(&input, 0, flags) == &input); WANT(Live() == 0 && !g_wrong && g_deleted == (int)(flags & 1) && g_bases == streams + 1 && g_bases_[streams] == &input && input.After == 0x44444444); for (i = 0; i < streams; ++i) WANT(g_bases_[i] == &first[i].Table);
    }
""")
# ---- decals and particles: ClearDecal is ClearParticle with other offsets
t=head('00af5090'); i=t.index('int main()')
def sub(t,*S_):
    for o,n,c in S_: assert t.count(o)==c,(o,t.count(o)); t=t.replace(o,n)
    return t
def never(a,known):
    U=[s for s in undefined(P+'/on/obj/%s.obj'%a) if s not in CRT and s not in known and '??$' not in s and not (s.startswith('??_G') and s==leaf(a))]; return ''.join('#pragma comment(linker, "/alternatename:%s=_Never")\n'%s for s in U)
KN=('??4?$vector@JV?$allocator@J@std@@@std@@QAEAAV01@ABV01@@Z','??1CBaseClass@@UAE@XZ','??0CBaseClass@@QAE@XZ')
t2=sub(t,('CParticleSystem::ClearParticle(it). For every list of the particle','CParticleSystem::ClearDecal(it). For every list of the decal',1),('unsigned long a[0x84 / 4]','unsigned long a[0x5C / 4]',1),('g_particle.a[0x20]','g_particle.a[0x16]',1),('?ClearParticle@CParticleSystem@NParticleEngine@@QAEXAAU?$_List_iterator@PAVCParticle@NParticleEngine@@U?$_Nonconst_traits@PAVCParticle@NParticleEngine@@@std@@@std@@@Z',leaf('00af5430') if 0 else '@@LEAF@@',1),('00af5090','00af5430',1),('(last && (engine ? i < stop : i == parents - 1 && stop == parents))','(last && i < stop)',1),('   // without an engine only the function\'s own handle is told','',1),('struct Particle {','struct Particle {                                              // a decal\n   ',1),
 ('extern "C" void __cdecl Never() { std::printf("a function that this row does not call\\n"); std::exit(1); }\n','extern "C" void __cdecl Never() { std::printf("a function that this row does not call\\n"); std::exit(1); }\n'+never('00af5430',KN),1))
own5430=next(k for k in __import__('re').findall(rb'\?ClearDecal@CParticleSystem@NParticleEngine@@QAE[ -~]*?@@@Z\0',open(P+'/on/obj/00af5430.obj','rb').read()))[:-1].decode(); write('00af5430',t2.replace('@@LEAF@@',own5430)); N_.append('00af5430')
t1=sub(t,('extern "C" void __cdecl Never() { std::printf("a function that this row does not call\\n"); std::exit(1); }\n','extern "C" void __cdecl Never() { std::printf("a function that this row does not call\\n"); std::exit(1); }\n'+never('00af5090',KN),1)); write('00af5090',t1); N_.append('00af5090')
# ---- all of them
def ALL(a,name,what,word,cnt,lists,parents,extra,OWN,tmpl,prim):
    T(a,name,'Every %s of the list is cleared (its primitive handles ended, its id lists freed), deleted and taken out of the list; the number goes down with each and is 0 at the end.'%what,'@Row@4',dict({'??1CBaseClass@@UAE@XZ':'@EndBase@4','??0CBaseClass@@QAE@XZ':'@NewBase@4'},**OWN),HEAP+"""static int g_bases, g_deleted; extern "C" void* __fastcall NewBase(void* self) { ++g_bases; return self; } extern "C" void __fastcall EndBase(void*) { --g_bases; }
struct Primitive { void* const* Table; long References; }; struct Handle { const void* Table; Primitive* Item; }; struct List { long *First, *Last, *End; }; struct Node { Node *Next, *Previous; char* Item; };
static int g_ended, g_cleared, g_gone; static void __fastcall Delete(Primitive* self) { WANT(self->References == 0); ++g_gone; } static void __fastcall Released(Primitive*, int, Handle*) { }
static void* const g_primitiveTable[4] = { (void*)Never, (void*)Delete, (void*)Never, (void*)Released };
static void* __fastcall EndHandle(Handle* self, int, unsigned int flags) { WANT(flags == 0); if (self->Item && --self->Item->References == 0) Delete(self->Item); self->Item = 0; ++g_ended; return self; }
static void* const g_handleTable[1] = { (void*)EndHandle }; static char g_system[0x60]; static char* g_things[4]; static Node* g_list;
static void __fastcall ClearChild(void*, int, const Handle* parent, long id) { WANT(parent->Item != 0 && id == 40); ++g_cleared; }
"""+extra+"""extern "C" void __fastcall Row(void* self);
int main()
{
    static void* table[40]; static void* engine = table; int i, k; for (i = 0; i < 40; ++i) table[i] = (void*)Never; table[30] = (void*)ClearChild;
    for (int n = 0; n < 5; ++n) for (int mask = 0; mask < 1 << 2 * n; ++mask) for (int counted = 0; counted < 2; ++counted) {            // per thing: 1 an id, 2 a primitive, 3 both; 0 no list
        NewHeap(); memset(g_system, 0x21, sizeof g_system); Node list, *last = &list; Primitive primitives[4]; int lists = 0, held = 0; list.Next = list.Previous = &list; g_list = &list; At<Node*>(g_system, %s) = &list; At<long>(g_system, %s) = counted ? n : 9; At<void*>(g_system, 8) = &engine;
        for (i = 0; i < n; ++i) {
            int kind = mask >> 2 * i & 3; Node* node = (Node*)malloc(12); char* thing = g_things[i] = (char*)malloc(0xA0); memset(thing, 0, 0xA0); At<const void*>(thing, 0) = g_thingTable; node->Item = thing; node->Previous = last; node->Next = &list; last->Next = node; list.Previous = last = node;
            primitives[i].Table = g_primitiveTable; primitives[i].References = 1;
            if (kind) { ++lists; List* l = (List*)malloc(12); At<List*>(thing, %s) = l; At<List*>(thing, %s + 4) = At<List*>(thing, %s + 8) = l + 1; l->First = (long*)malloc(4); l->First[0] = 40; l->End = l->First + 1; l->Last = l->First + (kind & 1); }
            if (kind & 2) { ++held; Handle* h = (Handle*)malloc(8); At<Handle*>(thing, %s) = h; At<Handle*>(thing, %s + 4) = At<Handle*>(thing, %s + 8) = h + 1; h->Table = g_handleTable; h->Item = primitives + i; }
        }
        g_ended = g_cleared = g_gone = g_deleted = g_bases = 0; Row(g_system); int both = 0; for (i = 0; i < n; ++i) both += (mask >> 2 * i & 3) == 3;
        WANT(list.Next == &list && list.Previous == &list && At<long>(g_system, %s) == 0 && g_deleted == n && Live() == 0 && !g_wrong); WANT(g_gone == held && g_ended == held && g_cleared == both && g_bases == %s);
        for (k = 0; k < 0x60; ++k) WANT(k >= 8 && k < 12 || k >= %s && k < %s + 4 || k >= %s && k < %s + 4 || g_system[k] == 0x21);
    }
"""%(word,cnt,lists,lists,lists,parents,parents,parents,cnt,'0',word,word,cnt,cnt),tmpl)
ALL('00af56e0','CParticleSystem::DeleteAllParticles','particle','0x1C','0x48','0x84','0x90','''static void* __fastcall End(char* self, int, unsigned int flags) { WANT(flags == 1 && self == g_list->Next->Item && At<char*>(self, 0x88) == At<char*>(self, 0x84) && At<char*>(self, 0x94) == At<char*>(self, 0x90)); ++g_deleted; free(At<void*>(self, 0x84)); free(At<void*>(self, 0x90)); free(self); return self; }
static void* const g_thingTable[1] = { (void*)End };
''',{'??4?$vector@JV?$allocator@J@std@@@std@@*':'_Never'},(),0)
ALL('00af5770','CParticleSystem::DeleteAllDecals','decal','0x20','0x4C','0x5C','0x68','''static void* const g_thingTable[1] = { (void*)Never };
extern "C" void __fastcall Delete_(void* p) { WANT(p == g_things[g_deleted]); ++g_deleted; free(p); }
''',{'??3CDecal@NParticleEngine@@*':'@Delete_@4'},(),0)
# ---- camera of the engine
T('00b314e0','CEngineCamera::Process','A running debug script takes over. Else the window comes from the console size or the game window, the angles of view turn from turns into radians, and the matrix holds the right, up and forward vectors as columns.','@Row@12',
 {'?ZBUFFER_PARTITION_MAIN_SCENE_START@@3MB':'_g_start','?SetCameraState@*':'@Set@20','?AccurateNormalise@*':'@Normalise@4','?GetVerticalFOV@*':'@Vertical@4','?GetFOVFlags@*':'@Flags@4','?GetHorizontalFOV@*':'@Horizontal@4','?GFVBoxToABox@*':'@Window@8','?ProcessDebugScript@*':'@Script@4'},
"""#include <math.h>
struct Description { float window[4], matrix[12], place[3], horizontal, vertical; unsigned char twoAngles, p1[3]; float nearest, farthest, start, end; unsigned char valid, p2[3]; };
extern "C" { float g_start = 0.0625f; } static char g_self[0x240]; static float g_camera[9] = { 100, 200, 300, 0, 0, 2, 0, 3, 0 }, g_gameWindow[4]; static Description g_state; static int g_sets, g_scripts, g_windows, g_normalised; static unsigned long g_flags, g_flag;
extern "C" void __fastcall Script(void* self) { WANT(self == g_self); ++g_scripts; }
extern "C" void __fastcall Window(const void* from, float* to) { WANT(from == g_gameWindow); ++g_windows; for (int i = 0; i < 4; ++i) to[i] = 50.0f + i; }
extern "C" float __fastcall Horizontal(const void* self) { WANT(self == g_camera); return 0.25f; }
extern "C" float __fastcall Vertical(const void* self) { WANT(self == g_camera); return 0.125f; }
extern "C" unsigned long __fastcall Flags(const void* self) { WANT(self == g_camera); return g_flags; }
extern "C" void* __fastcall Normalise(float* v) { float l = (float)sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]); v[0] /= l; v[1] /= l; v[2] /= l; ++g_normalised; return v; }
extern "C" void __fastcall Set(void* self, int, const Description* state, unsigned long one, unsigned long flag) { WANT(self == g_self && (one & 0xff) == 1 && (flag & 0xff) == g_flag); ++g_sets; g_state = *state; }
extern "C" void __fastcall Row(void* self, int, unsigned long flag);
static bool Near(float a, float b) { return a - b < 1e-6f && b - a < 1e-6f; }
int main()
{
    At<void*>(g_self, 0xC) = g_camera; At<void*>(g_self, 0x10) = g_gameWindow; int i;
    for (int width = -1; width < 2; ++width) for (g_flags = 0; g_flags < 4; ++g_flags) for (g_flag = 0; g_flag < 2; ++g_flag) {
        At<long>(g_self, 0x200) = width * 640; At<long>(g_self, 0x204) = 480; g_self[0x218] = 1; g_sets = g_scripts = g_windows = g_normalised = 0; Row(g_self, 0, g_flag); WANT(g_scripts == 1 && g_sets == 0 && g_windows == 0);
        g_self[0x218] = 0; Row(g_self, 0, 0xCCCCCC00 | g_flag); WANT(g_scripts == 1 && g_sets == 1 && g_windows == (width < 1) && g_normalised == 3);
        static const float window[2][4] = { { 50, 51, 52, 53 }, { 0, 0, 640, 480 } }, matrix[12] = { 1, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0 }; for (i = 0; i < 4; ++i) WANT(g_state.window[i] == window[width > 0][i]);
        float sign = g_state.matrix[0]; WANT(sign == 1 || sign == -1); g_state.matrix[0] = 1; for (i = 0; i < 12; ++i) WANT(Near(g_state.matrix[i], matrix[i])); WANT(sign == 1);
        WANT(Near(g_state.horizontal, 1.5707964f) && Near(g_state.vertical, g_flags & 2 ? 0.7853982f : 0.0f) && g_state.twoAngles == (g_flags >> 1 & 1)); WANT(g_state.place[0] == 100 && g_state.place[1] == 200 && g_state.place[2] == 300);
        WANT(g_state.nearest == 0.1f && g_state.farthest == 4000.0f && g_state.start == 0.0625f && g_state.end == 0.99f && g_state.valid == 1);
    }
""")
# ---- water: the test of RenderBackground, which has this function in place, without the lists and textures
t=head('00b76bc0'); i=t.index('int main()'); j=t.index('static const CExpected g_expected'); H=t[:j]
H=H[H.index('#include'):].replace('@RenderBackground@12=?RenderBackground@CEngineWaterRenderer@@AAEXM@Z','@Setup@4=?SetupBackgroundShaderConstantsAndFog@CEngineWaterRenderer@@AAEXXZ').replace('extern "C" void __fastcall RenderBackground(void* self, void*, float time);','extern "C" void __fastcall Setup(void* self);')
k=H.index('enum { STATE_FIRST'); l=H.index('static char g_shaderData'); H=H[:k]+H[l:]
H='\n'.join(x for x in H.split('\n') if not x.startswith('extern "C" void __fastcall RenderBackgroundList'))
H=H.replace('=@RenderBackgroundList@16','=_Never').replace('static const bool g_captures = true;\n','extern "C" void __cdecl Never() { std::printf("a function that this row does not call\\n"); std::exit(1); }\n'); m=H.index('// The render manager: a state is'); H=H[:m]+H[H.index('\n',H.index('// it, parameter',m))+1:]
B='''// Behaviour test for 0x00B7F0F0 CEngineWaterRenderer::SetupBackgroundShaderConstantsAndFog(), linked with the object of the row.
// Four bone matrices of the settings; with the better water a user constant of the bump factors, else two constants of the pixel shader that are made at the first call only; then PrepareForRender, with each update flag by itself.
'''+H+t[t.index('#define BONES'):t.index('#define LISTS')].replace('#define HIGH "vs104:0 ps10C " BONES','#define HIGH BONES')+'''static bool Near(float a, float b) { return a - b < 1e-6f && b - a < 1e-6f; }
static void Run(bool highEnd)
{
    std::memset(g_self, 0, sizeof g_self); At<bool>(g_self, 0x274) = highEnd; At<float>(g_self, 0x5C0) = 0.5f; At<float>(g_self, 0x2DC) = 3.0f;
    At<void*>(g_shaderData, 0x3CC) = g_constants; At<void*>(g_lightingData, 0x3C) = g_diffuse; g_lighting = g_lightingData; std::memset(g_constants, 0, sizeof g_constants);
    Setup(g_self);
}
int main()
{
    int i; SetShaders(0, true, 0); Run(true); CHECKLOG(HIGH); CHECK(At<long>(g_shaderData, 0x3D8) == 0);
    for (i = 0; i < 2; ++i) {                                         // the constants are made at the first call only
        SetShaders(0, true, 0); Run(false); CHECKLOG(BONES "PixelConstants ");
        CHECK(At<unsigned long>(g_shaderData, 0x3D8) == 2 && Near(g_constants[5][0], 0.8f) && Near(g_constants[5][1], 0.8f) && g_constants[5][2] == 0 && g_constants[5][3] == 0);
        CHECK(g_constants[6][0] == 0 && Near(g_constants[6][1], 0.1f) && Near(g_constants[6][2], 1.6f) && Near(g_constants[6][3], 0.75f) && g_constants[4][3] == 0 && g_constants[7][0] == 0);
        g_diffuse[0] = 9;                                             // red of the colour is 0
    }
'''
q=t.index('    static const struct { unsigned long Flag;'); e=t.index('    SetShaders(0, false, 0); Run(SAME')
B+=t[q:e].replace('"texture0:0:7 texture1:0:7 texture2:0:7 " HIGH "%s" LISTS','HIGH "%s"').replace('Run(SAME, true, false, 7)','Run(true)')
B+='''    SetShaders(0, false, 0); Run(true); CHECKLOG(HIGH "ResetWorld ");
    SetShaders(4, true, 0); Run(true); CHECKLOG(HIGH "Presets17:320:0 Ambient ");
    if (g_bad) { std::printf("00b7f0f0 FAIL\\n"); return 1; }
    std::printf("00b7f0f0_TEST PASS\\n");
    return 0;
}
'''
write('00b7f0f0',B); N_.append('00b7f0f0')
# ---- deleting destructors, pairs, sizes
T('00b83d20','CEngineSimulationManager\'s deleting destructor for the second base class','The object begins 4 bytes before. Its three lists are emptied and freed, each entry gives up its reference; then the second base class ends, then the first; the object itself is freed only with the flag.','@Row@12',
 {'??1CBaseClassNonCopyable@@MAE@XZ':'@EndFirst@4','??1CEngineComponent@@UAE@XZ':'@EndSecond@4'},HEAP+"""struct Primitive { void* const* Table; long References; }; struct Node { Node *Next, *Previous; Primitive* Item; }; static char g_self[0x40]; static int g_step, g_deleted, g_gone;
static void __fastcall Delete(Primitive* self) { WANT(self->References == 0); ++g_gone; } static void* const g_table[2] = { (void*)Never, (void*)Delete };
extern "C" void __fastcall EndFirst(void* self) { WANT(self == g_self && g_step++ == 1); }
extern "C" void __fastcall EndSecond(void* self) { WANT(self == g_self + 4 && g_step++ == 0 && Live() == 0); }
void __cdecl operator delete(void* p) { WANT(p == g_self && g_step == 2); ++g_deleted; }
extern "C" void* __fastcall Row(void* self, int, unsigned int flags);
int main()
{
    for (int a = 0; a < 3; ++a) for (int b = 0; b < 3; ++b) for (int c = 0; c < 3; ++c) for (unsigned int flags = 0; flags < 4; ++flags) {
        NewHeap(); const int n[3] = { a, b, c }; Primitive held[3]; int i, k, gone = 0; memset(g_self, 0x22, sizeof g_self);
        for (i = 0; i < 3; ++i) {
            Node* list = (Node*)malloc(12); list->Next = list->Previous = list; At<Node*>(g_self, 0x10 + 4 * i) = list; held[i].Table = g_table; held[i].References = i == 2 ? 3 : n[i]; gone += i < 2 && n[i];
            for (k = 0; k <= n[i]; ++k) { Node* node = (Node*)malloc(12); node->Item = k < n[i] ? held + i : 0; node->Next = list; node->Previous = list->Previous; list->Previous->Next = node; list->Previous = node; }
        }
        g_step = g_deleted = g_gone = 0; WANT(Row(g_self + 4, 0, flags) == g_self); WANT(g_step == 2 && g_deleted == (int)(flags & 1) && Live() == 0 && !g_wrong && g_gone == gone && held[2].References == 3 - c && At<long>(g_self, 0xC) == 0x22222222);
    }
""")
T('00c25f40','CFader::Update','The ramped parameter goes on by the time step; the time at a zero output adds up and is 0 again with sound; the level goes down to 0 or up to 1 in its steps and then rests.','@Row@4',{'?Update@CRampedParam@@QAEXM@Z':'@Ramp@12'},"""struct Fader { float step, level; char param[0x34]; float silent, rate, up, down; long state; }; static float g_step; static int g_ramps;
static Fader g_fader; extern "C" void __fastcall Ramp(void* self, int, float step) { ++g_ramps; WANT(self == g_fader.param && step == g_step); }
extern "C" void __fastcall Row(Fader* self);
int main()
{
    static const float levels[6] = { 0.0f, 0.25f, 0.5f, 0.75f, 0.8125f, 1.0f };
    for (int value = 0; value < 5; ++value) for (int state = 0; state < 4; ++state) for (int l = 0; l < 6; ++l) {
        memset(&g_fader, 0, sizeof g_fader); static const float values[5] = { 0.0f, 0.5f, 6.28318531f, -6.28318531f, 3.125f }; *(float*)g_fader.param = values[value]; g_fader.param[0x30] = value > 1; bool sound = value == 1 || value == 4; /* an angle: a whole turn is 0 */ g_step = g_fader.step = 0.125f; g_fader.level = levels[l]; g_fader.silent = 2; g_fader.rate = 77; g_fader.up = 0.25f; g_fader.down = 0.5f; g_fader.state = state; g_ramps = 0;
        float level = levels[l]; long next = state; if (state == 0) { if (level > 0.5f) level -= 0.5f; else { level = 0; next = 2; } } if (state == 1) { if (1 - level > 0.25f) level += 0.25f; else { level = 1; next = 3; } }
        Row(&g_fader); WANT(g_ramps == 1 && g_fader.level == level && g_fader.state == next && g_fader.silent == (!sound || level == 0 ? (!sound || levels[l] == 0 ? 2.125f : 2.0f) : 0.0f) && g_fader.step == 0.125f && g_fader.rate == 77 && g_fader.up == 0.25f && g_fader.down == 0.5f);
    }
""")
PAIR="""static char g_self[0x10]; static int g_step; extern "C" void __fastcall Base(void* self) { WANT(self == g_self + 4 && g_step++ == 0); }
extern "C" void __fastcall String(void* self) { WANT(self == g_self && g_step++ == 1); }
"""
PO={'??1CCharString@@QAE@XZ':'@String@4','??1CScriptGameResourceObjectScriptedThingBase@@UAE@XZ':'@Base@4'}
T('00cd27b4','the destructor of pair<const CCharString, CScriptGameResourceObjectScriptedThingBase>','First the thing at +4, then the name.','@Row@4',PO,PAIR+"""extern "C" void __fastcall Row(void* self);
int main()
{
    Row(g_self); WANT(g_step == 2);
""")
T('00cd2c1e','the deleting destructor of pair<const CCharString, CScriptGameResourceObjectScriptedThingBase>','First the thing at +4, then the name; the pair itself is freed only with the flag.','@Row@12',PO,PAIR+"""static int g_deleted; void __cdecl operator delete(void* p) { ++g_deleted; WANT(p == g_self && g_step == 2); }
extern "C" void* __fastcall Row(void* self, int, unsigned int flags);
int main()
{
    for (unsigned int flags = 0; flags < 4; ++flags) { g_step = g_deleted = 0; WANT(Row(g_self, 0, flags) == g_self && g_step == 2 && g_deleted == (int)(flags & 1)); }
""")
T('00f25ca0','CArenaWaveDef::GetSizeofClass','0x3C bytes, for any object.','@Row@4',{},"""extern "C" unsigned long __fastcall Row(void* self);
int main()
{
    char object[0x3C]; WANT(Row(object) == 0x3C); WANT(Row(0) == 0x3C);
""")
T('00f39d10','CSurfaceCompositor\'s deleting destructor','The target at +0x10 is released (its counter ended at 0), an open capture block is restored, then comes the base class; the object itself is freed only with the flag.','@Row@12',
 {'??1CBaseClass@@UAE@XZ':'@EndBase@4','?RestoreCaptureBlock@*':'@Restore@4','?StateManager@CRenderStateCaptureBlock@@0PAVCRenderStateManager@@A':'_g_states'},"""static char g_manager[4]; extern "C" { void* g_states = g_manager; } struct Counter { long count; void (__fastcall *end)(void*); void* data; };
struct Compositor { void* table; void* surface; bool open; char p1[3]; long blend; void* target; Counter* counter; long after; }; static Compositor g_self; static Counter g_counter; static int g_ended, g_restored, g_bases, g_freedSelf, g_freedCounter;
static void __fastcall End(void* data) { WANT(data == &g_bases && g_counter.count == 0); ++g_ended; }
void __cdecl operator delete(void* p) { if (p == &g_self) { ++g_freedSelf; WANT(g_bases == 1); } else { ++g_freedCounter; WANT(p == &g_counter && g_ended == 1); } }
extern "C" void __fastcall Restore(void* self) { WANT(self == g_manager && !g_self.open && !g_bases); ++g_restored; }
extern "C" void __fastcall EndBase(void* self) { WANT(self == &g_self); ++g_bases; }
extern "C" void* __fastcall Row(void* self, int, unsigned int flags);
int main()
{
    for (int count = 0; count < 3; ++count) for (int open = 0; open < 2; ++open) for (unsigned int flags = 0; flags < 4; ++flags) {
        g_self.open = open != 0; g_self.counter = count ? &g_counter : 0; g_self.target = (void*)5; g_self.after = 9; g_counter.count = count; g_counter.end = End; g_counter.data = &g_bases; g_ended = g_restored = g_bases = g_freedSelf = g_freedCounter = 0;
        WANT(Row(&g_self, 0, flags) == &g_self); WANT(g_ended == (count == 1) && g_freedCounter == g_ended && g_restored == open && g_bases == 1 && g_freedSelf == (int)(flags & 1) && g_self.target == 0 && g_self.counter == 0 && !g_self.open && g_self.after == 9); WANT(count < 2 || g_counter.count == 1);
    }
""")
# ---- hit parameters
T('007a3bc0','CHitParameters::CHitParameters','The flags start as the game wants them; the map of damage is empty with its own header node; the vectors, numbers and both pointers are empty.','@Row@4',{'??0CBaseIntelligentPointer@@QAE@XZ':'@NewPointer@4'},HEAP+"""static char g_self[0x70]; static int g_pointers; extern "C" void* __fastcall NewPointer(void* self) { WANT(self == g_self + 0x50 + 8 * g_pointers); ++g_pointers; At<long>(self, 0) = 0; At<long>(self, 4) = 0; return self; }
namespace std {
enum none { }; template<class A, class B> struct pair; template<class P> struct _Select1st; template<class T> struct less; template<class T> class allocator; template<class K, class V, class S, class C, class A> class _Rb_tree { public: ~_Rb_tree(); };
}
enum EDamageAttribute; typedef std::pair<const EDamageAttribute, float> Damage;
std::_Rb_tree<EDamageAttribute, Damage, std::_Select1st<Damage>, std::less<EDamageAttribute>, std::allocator<Damage> >::~_Rb_tree() { Never(); }
extern "C" void* __fastcall Row(void* self);
int main()
{
    static const char flags[15] = { 0, 0, 1, 0, 0, 0, 1, 0, 1, 1, 1, 0, 0, 0, 0 }; int i; NewHeap(); memset(g_self, 0x55, sizeof g_self); WANT(Row(g_self) == g_self); WANT(Live() == 1 && g_blocks[0].size == 0x18 && g_pointers == 2);
    WANT(g_self[0] == 0 && g_self[1] == 0 && g_self[2] == 0x55); for (i = 0; i < 15; ++i) WANT(g_self[0x1A + i] == flags[i]); WANT(At<float>(g_self, 0x2C) == 0);
    char* header = At<char*>(g_self, 0x30); WANT(header == g_blocks[0].at && header[0] == 0 && At<long>(header, 4) == 0 && At<char*>(header, 8) == header && At<char*>(header, 0xC) == header && At<long>(g_self, 0x34) == 0);
    for (i = 0x3C; i < 0x50; i += 4) WANT(At<long>(g_self, i) == 0); WANT(At<long>(g_self, 0x50) != 0 && At<long>(g_self, 0x50) == At<long>(g_self, 0x58) && At<long>(g_self, 0x54) == 0 && At<long>(g_self, 0x5C) == 0 && At<long>(g_self, 0x60) == 0x55555555);
""",tmpl=('??1?$_Rb_tree@',))
# ---- tests of HEAD that link the object
t=head('0092a8a0'); t=sub(t,('extern "C" { float LookFov = 0.125f; }\n#pragma comment(linker, "/alternatename:?LookFov@@3MA=_LookFov")\n','static const float LookFov = 0.01f;                                   // a static number of the file\n',1),('extern "C" void __cdecl Never() { std::printf("a function that this row does not call\\n"); std::exit(1); }     // what the object names beside: tables and copies\n','extern "C" void __cdecl Never() { std::printf("a function that this row does not call\\n"); std::exit(1); }     // what the object names beside: GoToLibrary, tables and copies\n@@N@@',1))
import re as _r
kn=set(_r.findall(r'alternatename:(\S+?)=[@_]',t)); write('0092a8a0',t.replace('@@N@@',never('0092a8a0',kn))); N_.append('0092a8a0')
t=head('005beb57'); t=_r.sub(r'(, [012], )(20|12\.5|12\.6|3)(\.0)?f',lambda m:m[1]+{'20':'60.0f','12.5':'51.0f','12.6':'51.1f','3':'20.0f'}[m[2]],t); t=sub(t,('extern "C" { float g_edge = 12.5f; }\n#pragma comment(linker, "/alternatename:?g_mapEdgeZ@@3MB=_g_edge")\n','',1),('above the edge height','above the height 51',1)); write('005beb57',t); N_.append('005beb57')
t=head('00b812f0'); write('00b812f0',sub(t,('?g_pEngineSimulationManager@@3PAVCEngineSimulationManager@@A','?GPSimulationManager@NEngineInternal@@3PAVCEngineSimulationManager@@A',1))); N_.append('00b812f0')
