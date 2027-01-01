"""tLEFT3.py : tests of C_ONE_LEFT3 on the rows' own objects (helpers T, HEAP of tLEFT1.py). Writes w/LEFT3/rebuild/tests/.."""
import os
X=open(os.environ['S']+'/keep/ED6/e/tLEFT1.py').read(); i=X.index("# ---- the profile manager's display modes")
exec(X[:i].replace("P='w/LEFT1'","P='w/LEFT3'").replace('w/LEFT1','w/LEFT3')); CRT=CRT+('__aullrem','??_L@YGXPAXIHP6EX0@Z1@Z','??_M@YGXPAXIHP6EX0@Z@Z')
RAND='static unsigned long g_seed = 77; static int Random(int n) { g_seed = g_seed * 0x343FD + 0x269EC3; return (int)((g_seed >> 16) % n); }\n'
# ---- maps: a tree of any shape over the nodes in g_list (STLport: colour, parent, left, right, value)
TREE=RAND+'''struct Node { long colour; Node *parent, *left, *right; long value[8]; }; static Node g_head, g_nodes[12]; static Node* g_list[12]; static int g_size;
static Node* Range(int low, int high, Node* parent) { if (low >= high) return 0; int middle = low + Random(high - low); Node* n = g_list[middle]; n->parent = parent; n->left = Range(low, middle, n); n->right = Range(middle + 1, high, n); return n; }
static void Tree() { g_head.parent = Range(0, g_size, &g_head); g_head.left = g_size ? g_list[0] : &g_head; g_head.right = g_size ? g_list[g_size - 1] : &g_head; }
static void Nodes(int n) { g_size = n; for (int i = 0; i < n; ++i) { memset(g_nodes + i, 0x55, sizeof(Node)); g_list[i] = g_nodes + i; } Tree(); }
'''
T_=T
def T(a,*q,**k):
    if a!='00429cfb': T_(a,*q,**k)      # left the kit; its test waits here
T('00429cfb','_Rb_tree_iterator::operator++ over map<unsigned long, NUISystem::CUIState>','The iterator goes to the next node in order and behind the last one to the head; it returns itself.','@Row@4',{},TREE+'''extern "C" void* __fastcall Row(Node** self);
int main()
{
    for (int round = 0; round < 400; ++round) { int n = 1 + Random(12), i; Nodes(n); Node* at = g_head.left; for (i = 0; i < n; ++i) { WANT(at == g_nodes + i); WANT(Row(&at) == &at); } WANT(at == &g_head); if (g_bad) break; }
''')
T('0055e7f0','CTCHeroOnlineScoreboard::IsScoreboardEmpty','The downloaded clan scoreboard (map at +0x44) is empty when no activity has a score; a score anywhere makes it not empty.','@Row@4',{},TREE+'''extern "C" bool __fastcall Row(void* self);
int main()
{
    static char self[0x60], scores[64];
    for (int round = 0; round < 400; ++round) {
        int n = Random(13), filled = n ? Random(n + 1) : 0, i; Nodes(n); memset(self, 0x33, sizeof self); At<void*>(self, 0x44) = &g_head;   // filled == n: nobody has a score
        for (i = 0; i < n; ++i) { long start = Random(2) ? (long)scores : 0; if (i == filled) start = (long)scores; g_nodes[i].value[0] = i; g_nodes[i].value[1] = start; g_nodes[i].value[2] = start + (i == filled ? 8 * (1 + Random(3)) : 0); g_nodes[i].value[3] = start + 40; }
        WANT(Row(self) == (filled == n)); if (g_bad) break;
    }
''')
T('006e60f0','CScriptConversationManager::FrameUpdate','Every conversation is updated once, in order of its number; a conversation may take itself out of the map while it is updated.','@Row@4',{'?FrameUpdate@CScriptConversation@@QAEXXZ':'@Update@4'},TREE+'''static int g_updates, g_order[16], g_leaves;
extern "C" void __fastcall Update(long* self)
{
    int i = 0; while (i < g_size && g_list[i]->value + 1 != self) ++i; WANT(i < g_size); if (i == g_size) return; g_order[g_updates++ & 15] = (int)(g_list[i] - g_nodes);
    if (g_leaves >> (g_list[i] - g_nodes) & 1) { Node* gone = g_list[i]; for (; i + 1 < g_size; ++i) g_list[i] = g_list[i + 1]; --g_size; Tree(); memset(gone, 0xDD, sizeof *gone); }
}
extern "C" void __fastcall Row(void* self);
int main()
{
    for (int round = 0; round < 400; ++round) { int n = Random(13), i; Nodes(n); void* self[3] = { &g_head, 0, 0 }; g_updates = 0; g_leaves = Random(2) ? Random(0x1000) : 0; Row(self); WANT(g_updates == n); for (i = 0; i < n; ++i) WANT(g_order[i] == i); WANT(self[0] == &g_head); if (g_bad) break; }
''')
T('007334f0','CTCCombat::ClearCombatVariables','The combo, block and timer members get their start values and both timers of every ability in the map (+0x70) are set to -1; nothing else is written.','@Row@4',{},TREE+'''extern "C" void __fastcall Row(void* self);
int main()
{
    for (int round = 0; round < 400; ++round) {
        static char self[0x98], want[0x98]; static Node nodes[12]; int n = Random(13), i; Nodes(n); memset(self, 0x33, sizeof self); At<void*>(self, 0x70) = &g_head; memcpy(want, self, sizeof self); memcpy(nodes, g_nodes, sizeof nodes); Node head = g_head;
        At<long>(want, 0x0C) = -777; At<long>(want, 0x10) = -999; At<long>(want, 0x14) = At<long>(want, 0x18) = At<long>(want, 0x1C) = At<long>(want, 0x68) = 0; At<long>(want, 0x50) = At<long>(want, 0x64) = -1; At<long>(want, 0x60) = 0; want[0x80] = 1;
        for (i = 0; i < n; ++i) nodes[i].value[3] = nodes[i].value[4] = -1;
        Row(self); WANT(memcmp(self, want, sizeof self) == 0); WANT(memcmp(nodes, g_nodes, sizeof nodes) == 0); WANT(memcmp(&head, &g_head, sizeof head) == 0); if (g_bad) break;
    }
''')
# ---- arrays of longs, with or without a text in front
NEWH=HEAP+RAND
LONGS='''template<class T> class CArray { public: T* start; T* finish; T* room; };
static void Make(CArray<long>* a, int id) { int n = id % 4, j; a->start = n ? (long*)malloc(4 * n + 8) : 0; a->finish = a->start + n; a->room = n ? a->start + n + 2 : 0; for (j = 0; j < n; ++j) a->start[j] = id * 16 + j; }
static bool Own(const CArray<long>& a, int id, int spare)                  // the words of the number, in a block of its own that is as large as it has to be
{
    int n = id % 4, j, k = 0; if (!n) return !a.start && !a.finish && !a.room; if (a.finish - a.start != n || a.room - a.finish != spare) return false;
    for (j = 0; j < n; ++j) if (a.start[j] != id * 16 + j) return false; while (k < g_count && !(g_blocks[k].live && g_blocks[k].at == (char*)a.start)) ++k; return k < g_count && g_blocks[k].size == 4u * (n + spare);
}
static int Blocks(int first, int n) { int c = 0; for (int i = 0; i < n; ++i) c += (first + i) % 4 != 0; return c; }
'''
DESC=LONGS+'''static int g_names[64], g_texts;                                            // a text is the address of its counter
class CStaticMapGenerationVisibiilityInfo { public: struct CSeaBodyDesc { int* Identifier; CArray<long> Maps; }; }; typedef CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc Desc;
static void Make(Desc* d, int id) { d->Identifier = g_names + id; ++g_names[id]; Make(&d->Maps, id); }
static bool Own(const Desc& d, int id, int spare) { return d.Identifier == g_names + id && Own(d.Maps, id, spare); }
extern "C" void* __fastcall Text(int** self, int, int* const* other) { *self = *other; ++**other; ++g_texts; return self; }
extern "C" void __fastcall Drop(int** self) { --**self; *self = 0; }
'''
TEXT={'??0CCharString@@QAE@ABV0@@Z':'@Text@12'}
COPY='''namespace std { struct __false_type { }; template<class I, class F> F __fastcall __uninitialized_copy(I first, I last, F result, const __false_type&); }   // the row
int main()
{
    for (int n = 0; n < 7; ++n) for (int first = 1; first < 5; ++first) {
        static ELEMENT from[8], to[9]; int i; NewHeap();RESET memset(from, 0xEE, sizeof from); memset(to, 0xEE, sizeof to); for (i = 0; i < n; ++i) Make(from + i, first + i);
        WANT(std::__uninitialized_copy(from, from + n, to + 1, std::__false_type()) == to + 1 + n); WANT(Live() == 2 * Blocks(first, n) && g_wrong == 0);COUNT
        for (i = 0; i < n; ++i) WANT(Own(from[i], first + i, 2) && Own(to[1 + i], first + i, 0)); for (i = 0; i < (int)sizeof to[0]; ++i) WANT(((unsigned char*)to)[i] == 0xEE && ((unsigned char*)(to + 1 + n))[i] == 0xEE);
    }
'''
FILL='''namespace std { struct __false_type { }; template<class I, class N, class V> I __fastcall __uninitialized_fill_n(I first, N n, const V& value, const __false_type&); }   // the row
int main()
{
    for (int n = 0; n < 7; ++n) for (int id = 1; id < 5; ++id) {
        static ELEMENT to[9]; ELEMENT value; int i, one = id % 4 != 0; NewHeap();RESET memset(to, 0xEE, sizeof to); Make(&value, id);
        WANT(std::__uninitialized_fill_n(to + 1, (unsigned int)n, value, std::__false_type()) == to + 1 + n); WANT(Live() == (n + 1) * one && g_wrong == 0);COUNT
        WANT(Own(value, id, 2)); for (i = 0; i < n; ++i) WANT(Own(to[1 + i], id, 0)); for (i = 0; i < (int)sizeof to[0]; ++i) WANT(((unsigned char*)to)[i] == 0xEE && ((unsigned char*)(to + 1 + n))[i] == 0xEE);
    }
'''
def el(t,e,reset,count): return t.replace('ELEMENT',e).replace('RESET',reset).replace('COUNT',count)
SAY='has the same text and the same numbers in a block of its own, which is just large enough; no two share a block. The place behind the last one is returned and nothing is written outside.'
T('00518c00','std::__uninitialized_copy over CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc','Each copy '+SAY,None,TEXT,NEWH+DESC+el(COPY,'Desc',' g_texts = 0;',' WANT(g_texts == n);'))
T('00518c90','std::__uninitialized_fill_n over CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc','Each of the n copies '+SAY,None,TEXT,NEWH+DESC+el(FILL,'Desc',' g_texts = 0;',' WANT(g_texts == n);'))
T('00afe5c0','std::__uninitialized_copy over CArray<long>','Each copy '+SAY.replace('the same text and ',''),None,{},NEWH+LONGS+el(COPY,'CArray<long>','',''))
T('00afe4b0','std::__uninitialized_fill_n over CArray<long>','Each of the n copies '+SAY.replace('the same text and ',''),None,{},NEWH+LONGS+el(FILL,'CArray<long>','',''))
T('0051c110','vector<CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc>::_M_insert_overflow','The list moves to a block with room for its size plus the larger of its size and the number of new ones. The new ones stand at the place, the old ones round them (with "at the end" none behind them); the old elements and their block are gone.','@Row@28',{**TEXT,'??1CCharString@@QAE@XZ':'@Drop@4'},NEWH+DESC+'''struct List { Desc *start, *finish, *room; };
extern "C" void __fastcall Row(List* self, int, Desc* place, const Desc* value, const void* type, unsigned int count, bool atEnd);
int main()
{
    for (int n = 0; n < 6; ++n) for (int place = 0; place <= n; ++place) for (int count = n ? 0 : 1; count < 9; ++count) for (int which = 0; which < 3; ++which) {
        int i, k = 0, ids[16], length = n + (n > count ? n : count); bool inside = which == 1 && n > 0, atEnd = which == 2; char type; NewHeap(); memset(g_names, 0, sizeof g_names); List list; Desc other;
        list.start = n ? (Desc*)malloc(n * sizeof(Desc)) : 0; list.finish = list.room = list.start + n; for (i = 0; i < n; ++i) Make(list.start + i, 1 + i); int value = inside ? 1 : 9; if (!inside) Make(&other, 9);
        for (i = 0; i < place; ++i) ids[k++] = 1 + i; for (i = 0; i < count; ++i) ids[k++] = value; if (!atEnd) for (i = place; i < n; ++i) ids[k++] = 1 + i;
        int blocks = 0, texts[16] = { 0 }; for (i = 0; i < k; ++i) { blocks += ids[i] % 4 != 0; ++texts[ids[i]]; } if (!inside) ++texts[9];
        Row(&list, 0, list.start + place, inside ? list.start : &other, &type, count, atEnd);
        WANT(list.finish - list.start == k && list.room - list.start == length && g_wrong == 0); for (i = 0; i < k; ++i) WANT(Own(list.start[i], ids[i], 0)); WANT(Live() == 1 + blocks + !inside);
        for (i = 0; i < g_count; ++i) if (g_blocks[i].at == (char*)list.start) WANT(g_blocks[i].size == length * sizeof(Desc)); for (i = 1; i < 12; ++i) WANT(g_names[i] == texts[i]); if (g_bad) return 1;
    }
''')
OV='?_M_insert_overflow@?$vector@UCSeaBodyDesc@CStaticMapGenerationVisibiilityInfo@@*'
T('0051c800','CArray<CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc>::push_back','With room the copy is built behind the last element; without room _M_insert_overflow 0x0051C110 gets the end, the value, one and "at the end".','@Row@12',{**TEXT,OV:'@Grow@28'},NEWH+DESC+'''struct List { Desc *start, *finish, *room; }; static List g_list; static Desc g_raw[8], g_value; static int g_grown;
extern "C" void __fastcall Grow(List* self, int, Desc* place, const Desc* value, const void* type, unsigned int count, unsigned long atEnd) { WANT(self == &g_list && place == g_list.finish && value == &g_value && type != 0 && count == 1 && (atEnd & 0xff) == 1); ++g_grown; }
extern "C" void __fastcall Row(List* self, int, const Desc* value);
int main()
{
    for (int n = 0; n < 6; ++n) for (int room = 0; room < 3; ++room) for (int id = 1; id < 5; ++id) {
        int i, one = id % 4 != 0; NewHeap(); g_texts = g_grown = 0; memset(g_raw, 0xEE, sizeof g_raw); g_list.start = g_raw; g_list.finish = g_raw + n; g_list.room = g_raw + n + room; for (i = 0; i < n; ++i) Make(g_raw + i, 10 + i); Make(&g_value, id); int blocks = Blocks(10, n);
        Row(&g_list, 0, &g_value); WANT(g_list.start == g_raw && g_list.room == g_raw + n + room && g_list.finish == g_raw + n + (room != 0) && g_grown == (room == 0) && g_texts == (room != 0) && g_wrong == 0);
        for (i = 0; i < n; ++i) WANT(Own(g_raw[i], 10 + i, 2)); WANT(Own(g_value, id, 2)); if (room) WANT(Own(g_raw[n], id, 0)); WANT(Live() == blocks + one + (room != 0) * one); for (i = 0; i < (int)sizeof g_raw[0]; ++i) WANT(((unsigned char*)(g_raw + n + (room != 0)))[i] == 0xEE);
    }
''')
T('00477428','vector<float>::vector(const vector<float>&)','_Vector_base 0x00450E3A is asked for as many floats as the other one holds; __uninitialized_copy 0x0045EFE5 copies them there, and what it returns is the end.','@Row@12',{'??0?$_Vector_base@MV?$allocator@M@std@@@std@@QAE@IABV?$allocator@M@1@@Z':'@Base@16'},'''struct List { float *start, *finish, *room; }; static float g_from[16], g_to[16]; static List g_other, g_self; static int g_steps;
extern "C" void* __fastcall Base(List* self, int, unsigned int count, const void* allocator) { WANT(self == &g_self && count == (unsigned int)(g_other.finish - g_other.start) && allocator != 0 && g_steps++ == 0); self->start = self->finish = g_to + 2; self->room = g_to + 2 + count; return self; }
namespace std { struct __true_type { }; template<class I, class F> F __fastcall __uninitialized_copy(I first, I last, F result, const __true_type&)
{ WANT(first == g_other.start && last == g_other.finish && result == g_to + 2 && g_steps++ == 1); while (first != last) *result++ = *first++; return result; }
template float* __fastcall __uninitialized_copy<const float*, float*>(const float*, const float*, float*, const __true_type&); }
extern "C" void* __fastcall Row(List* self, int, const List* other);
int main()
{
    for (int n = 0; n < 10; ++n) for (int spare = 0; spare < 3; ++spare) {
        int i; for (i = 0; i < 16; ++i) { g_from[i] = 100.0f + i; g_to[i] = -1; } g_other.start = g_from + 1; g_other.finish = g_from + 1 + n; g_other.room = g_from + 1 + n + spare; List before = g_other; memset(&g_self, 0xCD, sizeof g_self); g_steps = 0;
        WANT(Row(&g_self, 0, &g_other) == &g_self && g_steps == 2 && g_self.start == g_to + 2 && g_self.finish == g_to + 2 + n && g_self.room == g_to + 2 + n && memcmp(&before, &g_other, sizeof before) == 0); for (i = 0; i < 16; ++i) WANT(g_to[i] == (i >= 2 && i < 2 + n ? 99.0f + i : -1.0f));
    }
''',tmpl=('??$__uninitialized_copy',))
T('004773f1','CEngineLocalDetailLayerDef::CEngineLocalDetailLayerDef(const CEngineLocalDetailLayerDef&)','The base class is copied first, then SpacingFromLayer (+0x3C, 0x00477428), then Objects (+0x48, 0x004774D6); the class has its own table.','@Row@12',
 {'??0CParentDefClassBase@@QAE@ABV0@@Z':'@Base@12','??0?$vector@MV?$allocator@M@std@@@std@@QAE@ABV01@@Z':'@Floats@12','??0?$vector@VCEngineLocalDetailObjectDef@@V?$allocator@VCEngineLocalDetailObjectDef@@@std@@@std@@QAE@ABV01@@Z':'@Objects@12'},'''static char g_self[0x60], g_other[0x60]; static int g_steps; static void* g_baseTable[2];
extern "C" void* __fastcall Base(char* self, int, const char* other) { WANT(self == g_self && other == g_other && g_steps++ == 0); At<void*>(self, 0) = g_baseTable; return self; }
extern "C" void* __fastcall Floats(char* self, int, const char* other) { WANT(self == g_self + 0x3C && other == g_other + 0x3C && g_steps++ == 1 && At<void*>(g_self, 0) != g_baseTable); At<long>(self, 0) = 5; return self; }
extern "C" void* __fastcall Objects(char* self, int, const char* other) { WANT(self == g_self + 0x48 && other == g_other + 0x48 && g_steps++ == 2); At<long>(self, 0) = 6; return self; }
extern "C" void* __fastcall Row(char* self, int, const char* other);
int main()
{
    int i; memset(g_self, 0xCD, sizeof g_self); memset(g_other, 0x11, sizeof g_other); WANT(Row(g_self, 0, g_other) == g_self && g_steps == 3); WANT(At<void*>(g_self, 0) != g_baseTable && At<long>(g_self, 0) != (long)0xCDCDCDCD && At<long>(g_self, 0x3C) == 5 && At<long>(g_self, 0x48) == 6);
    for (i = 4; i < 0x60; ++i) if (!(i >= 0x3C && i < 0x40) && !(i >= 0x48 && i < 0x4C)) WANT((unsigned char)g_self[i] == 0xCD); for (i = 0; i < 0x60; ++i) WANT(g_other[i] == 0x11);
''')
# ---- the hero's strike speed
T('006d6870','CTCHeroExperience::GetMeleeStrikeAnimationSpeedMultiplier','The weight at +0xF8 of the combat definition (+0x58) says how far the value lies on the way from the low one at +0xF4 to the high one at +0xF0. The definition is held meanwhile; the last one who holds it deletes it. The two values are read from the definition the hero has after the weight was asked.','@Row@4',
 {'?GetParameter@CHeroAbilityStatWeight@@QBEMABVCTCHeroExperience@@@Z':'@Weight@12'},'''static char g_hero[0x80], g_first[0x120], g_second[0x120]; static long g_held; static float g_part; static bool g_change; static int g_asked, g_deleted;
static void __fastcall Delete(void* self) { WANT(self == g_first && g_asked == 1); ++g_deleted; }
extern "C" float __fastcall Weight(const void* self, int, const void* hero) { WANT(self == g_first + 0xF8 && hero == g_hero && At<long>(g_first, 4) == g_held + 1 && g_deleted == 0); ++g_asked; if (g_change) At<void*>(g_hero, 0x58) = g_second; return g_part; }
extern "C" float __fastcall Row(const void* self);
int main()
{
    static void* const table[3] = { (void*)Never, (void*)Delete, (void*)Never }; static const float parts[4] = { 0, 0.25f, 1, 1.5f };
    for (g_held = 0; g_held < 3; ++g_held) for (int part = 0; part < 4; ++part) for (int change = 0; change < 2; ++change) {
        g_part = parts[part]; g_change = change != 0; g_asked = g_deleted = 0; At<void*>(g_hero, 0x58) = g_first; At<void* const*>(g_first, 0) = At<void* const*>(g_second, 0) = table; At<long>(g_first, 4) = g_held; At<long>(g_second, 4) = 7; At<float>(g_first, 0xF0) = 2; At<float>(g_first, 0xF4) = 10; At<float>(g_second, 0xF0) = 5; At<float>(g_second, 0xF4) = 1;
        float want = change ? 1 + 4 * g_part : 10 - 8 * g_part; WANT(Row(g_hero) == want); WANT(g_asked == 1 && g_deleted == (g_held == 0) && At<long>(g_first, 4) == g_held && At<long>(g_second, 4) == 7);
    }
''')
T('00c3d090','CCodaContext::SetError','The first error stays; the callback (+0x7C) hears of it after it was written down. A later error changes nothing.','@Row@12',{'?CODA_Error@@3HA':'_g_error'},'''static char g_self[0x100]; static int g_calls, g_heard; extern "C" { int g_error; }
static void __stdcall Callback(int error) { ++g_calls; g_heard = error; WANT(g_error == error); }
extern "C" void __fastcall Row(void* self, int, int error);
int main()
{
    for (int before = -1; before < 3; ++before) for (int error = -2; error < 4; ++error) for (int call = 0; call < 2; ++call) {
        g_error = before; g_calls = 0; g_heard = 99; memset(g_self, 0x44, sizeof g_self); At<void*>(g_self, 0x7C) = call ? (void*)Callback : 0; Row(g_self, 0, error);
        bool first = before == 0; WANT(g_error == (first ? error : before)); WANT(g_calls == (first && call)); WANT(g_heard == (first && call ? error : 99)); for (int i = 0; i < 0x100; ++i) if (i < 0x7C || i > 0x7F) WANT(g_self[i] == 0x44);
    }
''')
# ---- creature scripts: what the callees answer is thrown; Plan() is what the function has to do with these answers
MIND=RAND+'''static int g_log[256], g_logged, g_want[256], g_wanted; static void Say(int what) { g_log[g_logged++ & 255] = what; } static void Want(int what) { g_want[g_wanted++ & 255] = what; }
static bool AsWanted() { return g_logged == g_wanted && g_logged < 256 && memcmp(g_log, g_want, g_logged * sizeof(int)) == 0; }
struct Vector { float X, Y, Z; }; struct Component { long type; void* object; }; static char g_self[0x40], g_brain[0x40], g_creature[0x200], g_part[16]; static Component g_components[8];
static void Creature(int type, bool has)                                 // the creature's components in order of their type, with or without the one that is asked for
{
    int n = 0, i, below = Random(4), above = Random(4); memset(g_creature, 0, sizeof g_creature); At<void*>(g_self, 4) = g_brain; At<void*>(g_brain, 0x18) = g_creature;
    for (i = 0; i < below; ++i) { g_components[n].type = type - below + i; g_components[n++].object = (void*)1; } if (has) { g_components[n].type = type; g_components[n++].object = g_part; } for (i = 0; i < above; ++i) { g_components[n].type = type + 1 + i; g_components[n++].object = (void*)2; }
    for (i = 0; i < n; ++i) At<unsigned long>(g_creature, 0x20 + 4 * (g_components[i].type >> 5)) |= 1ul << (g_components[i].type & 31); At<void*>(g_creature, 0x44) = g_components; At<void*>(g_creature, 0x48) = g_components + n; At<void*>(g_creature, 0x4C) = g_components + 8;
}
'''
MOVE={'?AIAction_MoveToPosProximity@*':'@Move@60'}; ITEM={'?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ':'@Item@4'}; END_={'?Terminate@CAIStateGroupBase@@QAEXXZ':'@End@4','?AIAction_DoNothing@*':'@Nothing@4'}
MOVEP='extern "C" long __fastcall Move(void* self, int, long repeat, Vector to, float near_, bool* reached, long movement, unsigned long one, unsigned long two, unsigned long three, const void* thing, unsigned long four, float distance)\n'
T('00911d90','CAIStateGroup_ChickenPanic::Update','As long as the last attacker is less than 8 away (height does not count) the chicken runs to the nearest place to flee to, if there is one, and waits; then the state ends.','@Row@4',
 {**ITEM,**END_,**MOVE,'?GetNearestFleePosition@*':'@Flee@20','?PeekPos@*':'@Peek@4','?GetPos@CThing@@QBEABVC3DVector@@XZ':'@Pos@4'},MIND+'''static char g_attacker[16]; static Vector g_here, g_there, g_peek, g_flee; struct Round { int attacker, way, place, go; }; static Round g_rounds[8]; static int g_round;
static const float g_ways[6][2] = { { 7.99f, 0 }, { 0, -7.5f }, { -5, 6 }, { 8, 0 }, { 0, 8 }, { 5, -7 } };   // the first three are near
static void Next() { Round& r = g_rounds[g_round]; g_here.X = 100; g_here.Y = 200; g_here.Z = 50; g_there.X = 100 + g_ways[r.way][0]; g_there.Y = 200 + g_ways[r.way][1]; g_there.Z = 950; g_flee.X = 3.0f + g_round; }
extern "C" void* __fastcall Item(const void* self) { WANT(self == g_creature + 0xF4); return g_rounds[g_round].attacker ? g_attacker : 0; }
extern "C" const Vector* __fastcall Pos(const void* self) { WANT(self == g_creature || self == g_attacker); return self == g_creature ? &g_here : &g_there; }
extern "C" const Vector* __fastcall Peek(const void* self) { WANT(self == g_attacker); return &g_peek; }
extern "C" bool __fastcall Flee(const void* self, int, const Vector* from, float distance, Vector* to) { WANT(self == g_part && from == &g_peek && distance == 8); Say(1); *to = g_flee; return g_rounds[g_round].place != 0; }
'''+MOVEP+'''{ WANT(self == g_self && repeat == 1 && to.X == g_flee.X && to.Y == 4 && to.Z == 5 && near_ == 1 && !*reached && movement == 5 && (one & 0xff) == 1 && (two & 0xff) == 0 && (three & 0xff) == 1 && !thing && (four & 0xff) == 1 && distance == 0); *reached = true; Say(2); return Random(5); }
extern "C" long __fastcall Nothing(void* self) { WANT(self == g_self); Say(3); int go = g_rounds[g_round].go; if (g_round < 7) ++g_round; Next(); return go; }
extern "C" void __fastcall End(void* self) { WANT(self == g_self); Say(4); }
extern "C" void __fastcall Row(void* self);
int main()
{
    g_flee.Y = 4; g_flee.Z = 5;
    for (int test = 0; test < 3000; ++test) {
        int i; for (i = 0; i < 8; ++i) { Round& r = g_rounds[i]; r.attacker = Random(6) != 0; r.way = Random(4) ? Random(3) : Random(6); r.place = Random(3) != 0; r.go = Random(5) ? 4 : Random(4); } g_rounds[7].go = 1; Creature(7, true); g_round = g_logged = g_wanted = 0; Next();
        for (i = 0; i < 8; ++i) { const Round& r = g_rounds[i]; if (!r.attacker || r.way > 2) break; Want(1); if (r.place) Want(2); Want(3); if (r.go != 4) break; } Want(4);
        Row(g_self); WANT(AsWanted()); if (g_bad) break;
    }
''')
T('0093e090','CAIStateGroup_MeleeCombatNearby2::MoveToEnemyCreatureCombatPosition','The creature goes to the place that the combat manager prefers, until it stands there or the state can not go on (true). The place is asked again when its number and the frame give a multiple of five or after more than six frames. Not in the melee any more, or another answer than 2, 3, 4: false. Answer 3: its prong is marked as invalid while it is in the melee.','@Row@4',
 {**ITEM,**MOVE,'?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ':'@World@4','?SetAttackerProngAsInvalid@*':'@Prong@12','?IsInMeleeAsAttacker@*':'@Melee@4','?IsEnemyCreatureInCombatPosition@*':'@There@4','?GetFrame@CWorld@@SIJXZ':'@Frame@0','?GetPreferredPos@*':'@Preferred@16'},MIND+'''static char g_world[0x80], g_manager[16], g_enemy[16]; static long g_frame; static float g_place; struct Round { int runs, there, melee, answer, still; long frames; }; static Round g_rounds[8]; static int g_round; static bool g_moved;
static bool __fastcall Runs(void* self, int, unsigned long flag) { WANT(self == g_self && (flag & 0xff) == 1); Say(1); return g_rounds[g_round].runs != 0; }
extern "C" void* __fastcall World(const void* self) { WANT(self == g_self); return g_world; }
extern "C" long __fastcall Frame() { return g_frame; }
extern "C" bool __fastcall There(const void* self) { WANT(self == g_self); Say(2); g_moved = false; return g_rounds[g_round].there != 0; }
extern "C" bool __fastcall Melee(const void* self) { WANT(self == g_creature); Say(3); return (g_moved ? g_rounds[g_round - 1].still : g_rounds[g_round].melee) != 0; }
extern "C" void* __fastcall Preferred(const void* self, int, Vector* out, const void* creature) { WANT(self == g_manager && creature == g_creature); Say(4); g_place += 1; out->X = g_place; out->Y = -g_place; out->Z = g_place * 2; return out; }
'''+MOVEP+'''{ WANT(self == g_self && repeat == 2 && to.X == g_place && to.Y == -g_place && to.Z == g_place * 2 && near_ == 0.5f && *reached == (g_round > 0) && movement == 5 && (one & 0xff) == 1 && (two & 0xff) == 0 && (three & 0xff) == 1 && thing == g_enemy && (four & 0xff) == 0 && distance == 0); *reached = true; Say(5); g_frame += g_rounds[g_round].frames; g_moved = g_rounds[g_round].answer == 3; return g_rounds[g_round++].answer; }
extern "C" void* __fastcall Item(const void* self) { WANT(self == g_self + 0x14); return g_enemy; }
extern "C" void __fastcall Prong(void* self, int, void* creature) { WANT(self == g_manager && creature == g_creature); Say(6); }
extern "C" bool __fastcall Row(void* self);
static bool Plan(unsigned __int64 number)
{
    long frame = g_frame, last = frame; Want(4); Want(1); if (!g_rounds[0].runs) return true;
    for (int i = 0;; ++i) {
        const Round& r = g_rounds[i]; Want(2); if (r.there) return true; Want(3); if (!r.melee) return false; if ((number + frame) % 5 == 0 || frame - last > 6) { Want(4); last = frame; }
        Want(5); frame += r.frames; if (r.answer == 3) { Want(3); if (r.still) Want(6); } else if (r.answer != 4 && r.answer != 2) return false; Want(1); if (!g_rounds[i + 1].runs) return true;
    }
}
int main()
{
    static void* table[16]; int i; for (i = 0; i < 16; ++i) table[i] = (void*)Never; table[14] = (void*)Runs; At<void*>(g_self, 0) = table; At<void*>(g_world, 0x4C) = g_manager;
    for (int test = 0; test < 5000; ++test) {
        for (i = 0; i < 8; ++i) { Round& r = g_rounds[i]; r.runs = Random(12) != 0; r.there = Random(12) == 0; r.melee = Random(12) != 0; r.answer = Random(8) ? 2 + Random(3) : Random(7); r.still = Random(2); r.frames = Random(3) ? 1 + Random(3) : Random(9); } g_rounds[7].there = 1;
        Creature(7, Random(3) != 0); unsigned __int64 number = ((unsigned __int64)Random(0x7FFF) << 40) + Random(0x7FFF) * 65536 + Random(0x7FFF); At<unsigned __int64>(g_creature, 0x18) = number; g_frame = Random(1000); g_round = g_logged = g_wanted = 0; g_moved = false; g_place = 0;
        bool want = Plan(number); WANT(Row(g_self) == want && AsWanted()); if (g_bad) break;
    }
''')
T('009357f0','CAIStateGroup_MinionFaceHero::Update','For up to six seconds the minion looks at the living hero; it ends earlier when it sees the player and the hero is less than 2.2 away, or when an action does not answer as expected.','@Row@4',
 {**ITEM,**END_,'?ConstantFPS@CMainGameComponent@@1JA':'_g_fps','?SetPItem@*':'@Set@12','??0CBaseIntelligentPointer@@QAE@XZ':'@Point@4','?GetPos@CThing@@QBEABVC3DVector@@XZ':'@Pos@4','?IsPlayerLineOfSight@*':'@Sight@4','?AIAction_LookAtThing@*':'@Look@28','?GetFrame@CWorld@@SIJXZ':'@Frame@0'},MIND+'''static char g_hero[0x100]; static long g_frame; static Vector g_here, g_there; extern "C" { long g_fps; } struct Pointer { const void* table; const void* item; }; static const void* g_pointer;
struct Round { int hero, look, sight, after, way, go; long frames; }; static Round g_rounds[8]; static int g_round, g_state;   // hero: 0 none, 1 dead, 2 alive
static const float g_ways[6][3] = { { 2, 0.5f, -0.5f }, { 0, 0, 2.1f }, { -1.2f, 1.2f, 1.2f }, { 2, 1, 0.1f }, { 0, 0.5f, 2.25f }, { -2.25f, 0, 0 } };                                // the first three are near
static void Next() { const Round& r = g_rounds[g_round]; g_state = r.hero; g_hero[0x91] = (char)(g_state == 1 ? 0xFF : 0xFE); g_here.X = 10; g_here.Y = 20; g_here.Z = 30; g_there.X = 10 + g_ways[r.way][0]; g_there.Y = 20 + g_ways[r.way][1]; g_there.Z = 30 + g_ways[r.way][2]; }
extern "C" long __fastcall Frame() { return g_frame; }
extern "C" void* __fastcall Item(const void* self) { WANT(self == g_self + 0x14); return g_state ? g_hero : 0; }
extern "C" void* __fastcall Point(Pointer* self) { self->table = self->item = 0; g_pointer = self; return self; }
extern "C" void __fastcall Set(Pointer* self, int, const void* item) { WANT(self == g_pointer && self->table != 0 && !self->item); self->item = item; }
extern "C" long __fastcall Look(void* self, int, long repeat, Pointer at, long part, float fov) { WANT(self == g_self && repeat == 1 && &at == g_pointer && at.item == g_hero && part == 0xF && fov == 0.0027777f); Say(1); return g_rounds[g_round].look; }
extern "C" bool __fastcall Sight(const void* self) { WANT(self == g_part); Say(2); g_state = g_rounds[g_round].after; g_hero[0x91] = (char)(g_state == 1 ? 1 : 0); return g_rounds[g_round].sight != 0; }
extern "C" const Vector* __fastcall Pos(const void* self) { WANT(self == g_creature || self == g_hero); return self == g_creature ? &g_here : &g_there; }
extern "C" long __fastcall Nothing(void* self) { WANT(self == g_self); Say(3); int go = g_rounds[g_round].go; g_frame += g_rounds[g_round].frames; if (g_round < 7) ++g_round; Next(); return go; }
extern "C" void __fastcall End(void* self) { WANT(self == g_self); Say(4); }
extern "C" void __fastcall Row(void* self);
int main()
{
    for (int test = 0; test < 5000; ++test) {
        int i; for (i = 0; i < 8; ++i) { Round& r = g_rounds[i]; r.hero = Random(10) ? 2 : Random(2); r.look = Random(10) ? 2 : Random(5); r.sight = Random(3) != 0; r.after = Random(6) ? 2 : Random(2); r.way = Random(4) ? 3 + Random(3) : Random(3); r.go = Random(8) ? 4 : Random(5); r.frames = Random(4) * 30; } g_rounds[7].hero = 0;
        bool sees = Random(4) != 0; Creature(0x34, sees); g_fps = Random(2) ? 30 : 20; g_frame = Random(1000); g_round = g_logged = g_wanted = 0; Next(); long passed = 0;
        for (i = 0;; ++i) { const Round& r = g_rounds[i]; if (r.hero != 2 || passed > g_fps * 6) break; Want(1); if (r.look != 2) break; if (sees) { Want(2); if (r.sight && r.after == 2 && r.way < 3) break; } Want(3); passed += r.frames; if (r.go != 4) break; } Want(4);
        Row(g_self); WANT(AsWanted()); if (g_bad) break;
    }
''')
# ---- five tests whose own CPlayerManager::GetPlayer returned a pointer: the rows have a reference (0x004498C0, 0x00449910)
import re as _r
for a in '0066fc90 00449d90 00449f90 0083c800 0083ca90'.split():
    t=head(a); n=t; n,c1=_r.subn(r'CPlayer\*( (?:CPlayerManager::)?GetPlayer\(long)',r'CPlayer&\1',n); n,c2=_r.subn(r'(\bGetPlayer\((?:MainPlayer|player|i)\))->',r'\1.',n); n,c3=_r.subn(r'(CPlayer& CPlayerManager::GetPlayer\(long \w+\)(?: const)? \{[^}]*return )&',r'\1',n)
    assert c1 and c2 and c3==c1/2,(a,c1,c2,c3); write(a,n)
# ---- CodaContext.cpp: eight functions of one file, one set of callees
CODA_={'_CodaMalloc':'_Take','_CodaFree':'_Give','??0CCodaObject@@QAE@XZ':'@Object@4','??0CCodaSource@@QAE@XZ':'@Source@4','??0CCoda2DSource@@QAE@XZ':'@Source2D@4','??0CCodaEAX@@QAE@_N@Z':'@Eax@12','?CODA_Error@@3HA':'_g_error','?CODA@@3VCCodaContext@@A':'_g_coda','?g_SalCaps@@3U_CCAPS@@A':'_g_caps',
 '?GetFree@CCodaObjectList@@QBEPAVCCodaObject@@XZ':'@GetFree@4','?RemoveFree@CCodaObjectList@@QAEXXZ':'@RemoveFree@4','?Add@CCodaObjectList@@QAEXPAVCCodaObject@@@Z':'@AddTo@12','?CreateStatic@CCodaObjectList@@QAEXPAVCCodaObject@@II@Z':'@Static@20','?ReleaseSource@*':'@Drop@12','?ReleaseListener@*':'@Drop@12','?ReleaseEnvironment@*':'@Drop@12',
 '?Create@CCoda3DSource@@UAE_NI@Z':'@MakeSource@12','?Create@CCodaListener@@QAE_NXZ':'@MakeListener@4','?Create@CCodaEnvironment@@QAEHXZ':'@MakeOther@4','?Create@CCodaEAX@@QAEHXZ':'@MakeOther@4','?Release@CCodaEAX@@QAEXXZ':'@Loose@4','?HasEAXHardwareSupport@CSalPlatform@@QBE_NXZ':'@HasEax@4',
 '?SetOutputConfig@CSalPlatform@@QAEHW4COUTPUTCONFIG@@H@Z':'@Config@16','?SetValidSpeakers@CCodaContext@@AAEXW4COUTPUTCONFIG@@@Z':'@Valid@12','?Create@CSalContext@@SAHPBU_CRESOURCEDESC@@PBUCPLATFORMDESC@@PAPAVCSalPlatform@@@Z':'_Sal','??1CCoda2DSource@@UAE@XZ':'@Gone@4','??1CCoda3DSource@@UAE@XZ':'@Gone@4','??1CCodaListener@@UAE@XZ':'@Gone@4','??1CCodaEnvironment@@UAE@XZ':'@Gone@4'}
CODAH='''extern "C" { int g_error; char g_coda[0x100]; unsigned long g_caps[0x40]; }
static char g_log[256], g_want[256], g_context[0x100], g_platform[16]; static int g_logs, g_wants; static void Log(char c) { if (g_logs < 255) g_log[g_logs++] = c; g_log[g_logs] = 0; } static void Want(char c) { g_want[g_wants++] = c; g_want[g_wants] = 0; }
static double g_room[1024]; static char *g_new, *g_top; static size_t g_size; static bool g_full, g_array, g_fails, g_is3D; static int g_born, g_break, g_told, g_list; static unsigned long g_asked; static void *g_free, *g_added, *g_item[4]; static int* g_nowhere;   // g_break: the n-th constructor ends with a fault
static int g_counts[4], g_stage; static const size_t g_sizes[4] = { 0x1BC, 0x1DC, 0x4C, 0x80 };                                                // Create: the four arrays
static void Reset() { g_logs = g_wants = g_born = g_break = g_told = g_stage = 0; g_log[0] = g_want[0] = 0; g_full = g_array = g_fails = false; g_added = &g_logs; g_new = g_top = (char*)g_room + 8; memset(g_room, 0x5A, sizeof g_room); memset(g_context, 0x44, sizeof g_context); At<void*>(g_context, 4) = g_platform; }
static void Next() { while (g_stage < 4 && g_counts[g_stage] <= 0) ++g_stage; }
extern "C" void* __cdecl Take(size_t size) { Log('N'); if (g_array) { Next(); g_size = g_sizes[g_stage & 3]; g_born = 0; WANT(size == g_size * g_counts[g_stage & 3] + 4); } else WANT(size == g_size); if (g_full) return 0; g_new = g_top; g_top += (size + 15) & ~15u; return g_new; }
extern "C" void __cdecl Give(void* p) { Log('F'); WANT(p == g_new); }
static void* Born(char* self, char what) { Log(what); WANT(self == (g_array ? g_new + 4 + g_size * g_born : g_new)); if (++g_born == g_break) *g_nowhere = 1; memset(self, 0x33, g_size); return self; }
extern "C" void* __fastcall Object(char* self) { return Born(self, 'o'); }
extern "C" void* __fastcall Source(char* self) { return Born(self, 's'); }
static bool __fastcall Is3D(const void* self) { Log('I'); WANT(self == g_item); return g_is3D; }
extern "C" bool __fastcall MakeSource(void* self, int, unsigned long caps) { Log('C'); WANT((self == g_item || self == g_new) && caps == g_asked); return !g_fails; }
static void* __fastcall Delete(void* self, int, unsigned int flag) { Log('D'); WANT(self == g_new && flag == 1); return self; }
static void* const g_table[8] = { (void*)Delete, (void*)Is3D, (void*)Never, (void*)MakeSource, (void*)Never, (void*)Never, (void*)Never, (void*)Never };
extern "C" void* __fastcall Source2D(char* self) { Born(self, '2'); At<void* const*>(self, 0) = g_table; return self; }
extern "C" void* __fastcall Eax(char* self, int, unsigned long hardware) { WANT((hardware & 0xff) == (unsigned long)g_is3D); Born(self, 'e'); At<void* const*>(self, 0) = g_table; return self; }
extern "C" bool __fastcall HasEax(const void* self) { Log('H'); WANT(self == g_platform); return g_is3D; }
extern "C" void* __fastcall GetFree(const void* list) { Log('G'); WANT(list == g_context + g_list); return g_free; }
extern "C" void __fastcall RemoveFree(void* list) { Log('R'); WANT(list == g_context + g_list); }
extern "C" void __fastcall AddTo(void* list, int, void* what) { Log('A'); WANT(list == g_context + g_list); g_added = what; }
extern "C" void __fastcall Static(void* list, int, void* objects, unsigned int size, unsigned int count) { static const int lists[4] = { 0x1C, 0x30, 0x44, 0x58 }; Log('S'); WANT(list == g_context + lists[g_stage & 3] && objects == g_new + 4 && size == g_size && (int)count == g_counts[g_stage & 3] && At<int>(g_new, 0) == (int)count && At<void*>(g_context, 8 + 4 * g_stage) == objects); ++g_stage; }
extern "C" void __fastcall Drop(void* context, int, void* what) { Log('X'); WANT(context == g_context && (what == g_item || what == g_new)); }
extern "C" bool __fastcall MakeListener(void* self) { Log('C'); WANT(self == g_item || self == g_new); return !g_fails; }
extern "C" int __fastcall MakeOther(void* self) { Log('C'); WANT(self == g_item || self == g_new); return g_fails ? -5 : 0; }
extern "C" void __fastcall Loose(void* self) { Log('L'); WANT(self == g_new); }
extern "C" int __fastcall Config(void* self, int, int config, int separation) { Log('P'); WANT(self == g_platform && config == 3 && separation == 77); return g_fails ? -5 : 0; }
extern "C" void __fastcall Valid(void* self, int, int config) { Log('V'); WANT(self == g_context && config == 3); }
extern "C" int __cdecl Sal(const void* resources, const void* platform, void** out) { Log('P'); WANT(resources == g_free && platform == g_platform + 1 && (void*)out == g_context + 4); *out = g_platform + 2; return g_fails ? -5 : 0; }
extern "C" void __fastcall Gone(void* self) { Log('~'); --g_born; WANT(self == g_new + 4 + g_size * (g_born - 1)); }
static void __stdcall Tell(int error) { Log('T'); g_told = error; WANT(g_error == error); }
static void __stdcall NotThis(int) { WANT(!"the callback of this context, not that of CODA"); }
static int g_wantError, g_wantTold; static void Errors(int mode) { g_error = mode & 1 ? 7 : 0; g_wantError = g_error; g_wantTold = 0; memset(g_coda, 0x22, sizeof g_coda); At<void*>(g_coda, 0x7C) = mode & 2 ? (void*)Tell : 0; At<void*>(g_context, 0x7C) = (void*)NotThis; }
static void WantError(int error) { if (g_wantError) return; g_wantError = error; if (At<void*>(g_coda, 0x7C)) { Want('T'); g_wantTold = error; } }
static bool AsWanted() { return strcmp(g_log, g_want) == 0 && g_error == g_wantError && g_told == g_wantTold; }
'''
CREATE='''static void All(int count, int list, size_t size, const char* built, int kind, void* (*row)())                                            // kind: 2, 3 a source; 1 an environment; 0 a listener
{
    static const int places[5] = { 1, 0x7FFFFFFF, -1, 0, -2 }; g_list = list; g_size = size;
    for (int p = 0; p < 5; ++p) for (int mode = 0; mode < 64; ++mode) {
        Reset(); Errors(mode); g_free = mode & 4 ? g_item : 0; g_item[0] = (void*)g_table; g_is3D = (mode & 8) != 0; g_fails = (mode & 16) != 0; g_full = (mode & 32) != 0; At<int>(g_context, count) = places[p]; void* item = 0;
        if (places[p] > 0) { Want('G'); item = g_free; if (kind > 1) { if (!item) WantError(-9); else { Want('I'); if (g_is3D != (kind == 3)) item = 0; } } } else if (places[p] == -1) { Want('N'); if (!g_full) { Want(*built); item = (char*)g_room + 8; } } else WantError(-9);
        bool have = item != 0; if (have) { Want('C'); if (g_fails) { if (kind == 1) WantError(-5); Want('X'); item = 0; } if (places[p] > 0) Want('R'); Want('A'); }
        WANT(row() == item); WANT(AsWanted()); WANT(g_added == (have ? item : &g_logs)); if (g_bad) return;
    }
    Reset(); Errors(2); At<int>(g_context, count) = -1; g_break = 1; int caught = 0; __try { row(); } __except (1) { ++caught; } Want('N'); Want(*built); Want('F'); WANT(caught == 1 && AsWanted());       // the constructor fails: the block goes back
    Reset(); Errors(2); At<int>(g_context, count) = -1; row();                                                                                // what the new one looks like
}
'''
def call(n): return 'extern "C" void* __fastcall Row(void* self%s);\nstatic void* Call() { return Row(g_context%s); }\n'%((', int, unsigned int caps',', 0, g_asked') if n else ('',''))
HEADSAY='A place of the list is used, or with -1 a new block; the first error goes to CODA_Error and to the callback of CODA.'
T('00c3da60','CCodaContext::Create2DSource',HEADSAY+' A source that can not be created is released and 0 is added.','@Row@12',CODA_,CODAH+CREATE+call(1)+'int main()\n{\n    g_asked = 0x12345; All(0x6C, 0x1C, 0x1BC, "2", 2, Call);\n')
T('00c3db80','CCodaContext::Create3DSource',HEADSAY+' Abilities that neither kind of 3D voice has are refused first (-8).','@Row@12',CODA_,CODAH+CREATE+call(1)+'''int main()
{
    g_caps[20] = 0x5; g_caps[8] = 0x12;
    for (g_asked = 0; g_asked < 64; ++g_asked) if (g_asked & ~0x17ul) for (int mode = 0; mode < 4; ++mode) { Reset(); Errors(mode); At<int>(g_context, 0x70) = -1; WantError(-8); WANT(Call() == 0 && AsWanted()); }
    for (g_asked = 0; g_asked < 64; ++g_asked) if (!(g_asked & ~0x17ul)) { All(0x70, 0x30, 0x1DC, "s", 3, Call); WANT(At<unsigned long>(g_new, 0) != 0x33333333); for (int i = 4; i < 0x1DC; ++i) WANT(g_new[i] == 0x33); if (g_bad) break; }
''')
T('00c3dcd0','CCodaContext::CreateListener',HEADSAY+' An empty list is no error.','@Row@4',CODA_,CODAH+CREATE+call(0)+'''int main()
{
    All(0x74, 0x44, 0x4C, "o", 0, Call); WANT(At<unsigned long>(g_new, 0) != 0x33333333 && At<unsigned long>(g_new, 0x48) == 0x80000000); for (int i = 4; i < 0x48; ++i) WANT(g_new[i] == 0x33);
''')
T('00c3dde0','CCodaContext::CreateEnvironment',HEADSAY+' An empty list is no error; the error of CCodaEnvironment::Create is.','@Row@4',CODA_,CODAH+CREATE+call(0)+'''int main()
{
    All(0x78, 0x58, 0x80, "o", 1, Call); WANT(At<unsigned long>(g_new, 0) != 0x33333333 && At<unsigned long>(g_new, 0x7C) == 0); for (int i = 4; i < 0x7C; ++i) WANT(g_new[i] == 0x33);
''')
T('00c3df10','CCodaContext::CreateEAX','The new object is told whether the platform has EAX hardware and is kept at +0x18. When it can not be created, the error is reported, it is released and deleted.','@Row@4',CODA_,CODAH+call(0)+'''int main()
{
    g_size = 0xF0;
    for (int mode = 0; mode < 32; ++mode) {
        Reset(); Errors(mode); g_is3D = (mode & 4) != 0; g_fails = (mode & 8) != 0; g_full = (mode & 16) != 0; Want('N'); if (!g_full) { Want('H'); Want('e'); Want('C'); if (g_fails) { WantError(-5); Want('L'); Want('D'); } }
        WANT(Call() == (g_full || g_fails ? 0 : g_new)); WANT(AsWanted()); WANT(At<void*>(g_context, 0x18) == (g_full ? (void*)0x44444444 : g_new));
    }
    Reset(); Errors(2); g_break = 1; int caught = 0; __try { Call(); } __except (1) { ++caught; } Want('N'); Want('H'); Want('e'); Want('F'); WANT(caught == 1 && AsWanted());
''')
T('00c3da00','CCodaContext::SetOutputConfig','The platform takes the configuration; then the valid speakers are set and the update bits 0x8E02 are added. An error is reported and nothing is changed.','@Row@16',CODA_,CODAH+'''extern "C" bool __fastcall Row(void* self, int, int config, int separation);
int main()
{
    for (int mode = 0; mode < 16; ++mode) {
        Reset(); Errors(mode); g_fails = (mode & 4) != 0; unsigned long bits = mode & 8 ? 0x10100 : 0xFFFFFFFF; At<unsigned long>(g_context, 0xA4) = bits; Want('P'); if (g_fails) WantError(-5); else Want('V');
        WANT(Row(g_context, 0, 3, 77) == !g_fails); WANT(AsWanted()); WANT(At<unsigned long>(g_context, 0xA4) == (g_fails ? bits : bits | 0x8E02)); WANT(At<void*>(g_context, 4) == g_platform);
    }
''')
T('00c3dfd0','CCodaContext::Create','The platform comes first; its error is reported. The four numbers come from the resources, if there are any. Each number above 0 makes an array with the number in front, built in order and given to its list; a missing block ends it with false. A constructor that fails takes back what was built.','@Row@16',CODA_,CODAH+'''extern "C" bool __fastcall Row(void* self, int, const void* resources, const void* platform);
static const char g_kinds[5] = "2soo"; static int g_ask[4];
static void Set(bool resources) { g_array = true; g_free = resources ? (void*)g_ask : 0; for (int i = 0; i < 4; ++i) { int own = resources ? 9 : g_counts[i]; At<int>(g_context, 0x6C + 4 * i) = own; g_ask[i] = resources ? g_counts[i] : 9; } }
static bool Call() { return Row(g_context, 0, g_free, g_platform + 1); }
int main()
{
    int i, j, k;
    for (k = 0; k < 256; ++k) for (int mode = 0; mode < 16; ++mode) {
        Reset(); Errors(mode); g_fails = (mode & 4) != 0; for (i = 0; i < 4; ++i) g_counts[i] = (k >> 2 * i & 3) - (k % 7 == 0 && i == 2 ? 1 : 0); Set((mode & 8) != 0); Want('P'); if (g_fails) WantError(-5); else for (i = 0; i < 4; ++i) if (g_counts[i] > 0) { Want('N'); for (j = 0; j < g_counts[i]; ++j) Want(g_kinds[i]); Want('S'); }
        WANT(Call() == !g_fails); WANT(AsWanted()); WANT(At<void*>(g_context, 4) == g_platform + 2); WANT(At<void*>(g_context, 0x18) == (g_fails ? (void*)0x44444444 : 0));
        for (i = 0; i < 4; ++i) { WANT(At<int>(g_context, 0x6C + 4 * i) == (g_fails && (mode & 8) ? 9 : g_counts[i])); if (g_fails || g_counts[i] <= 0) WANT(At<long>(g_context, 8 + 4 * i) == 0x44444444); } if (g_bad) return 1;
    }
    for (i = 0; i < 4; ++i) {                                                                                                               // no block for the i-th array; then a fault in its third constructor
        Reset(); Errors(2); for (j = 0; j < 4; ++j) g_counts[j] = j == i ? 4 : 0; Set(true); g_full = true; WANT(!Call()); Want('P'); Want('N'); WANT(AsWanted()); WANT(At<void*>(g_context, 8 + 4 * i) == 0);
        Reset(); Errors(2); Set(true); g_break = 3; int caught = 0; __try { Call(); } __except (1) { ++caught; } Want('P'); Want('N'); for (j = 0; j < 3; ++j) Want(g_kinds[i]); Want('~'); Want('~'); Want('F'); WANT(caught == 1); WANT(AsWanted()); if (g_bad) printf("%s\\n%s\\n", g_log, g_want);
    }
''')
# ---- two rows whose object calls vector<CBlendedEnvironmentTheme>'s copy constructor 0x008899C0 now: HEAD's test gives it that function
for a in ('0088a410','0088a440'):
    t=head(a); q='using NEnvironmentInternal::CEnvironmentThemeSetDay;\n'; nl='\r\n' if '\r\n' in t else '\n'; q=q.replace('\n',nl); assert t.count(q)==1
    write(a,t.replace(q,q+nl+'// The row calls the copy constructor of its themes, 0x008899C0.'+nl+'template std::vector<CBlendedEnvironmentTheme>::vector(const std::vector<CBlendedEnvironmentTheme>&);'+nl))
# ---- two constructors that stand in the unit of CodaContext.cpp too (thin rows with HEAD's text)
def leaf(a): return next(l.split()[2] for l in open((glob.glob(P+'/rebuild/src/compiled/*/*/*_%s.cpp'%a) or glob.glob(os.environ['S']+'/wt_ed2/rebuild/src/compiled/*/*/*_%s.cpp'%a))[0],encoding='latin1') if l.startswith('// Leaf:'))
def CTOR(a,name,say,table,size,letter,checks):
    T(a,name,say,'@Row@4',CODA_,CODAH+'''#pragma comment(linker, "/alternatename:_g_class=%s")
extern "C" void* const g_class[]; extern "C" void* __fastcall Row(void* self);
int main()
{
    g_size = 0x%X; Reset(); Want('%s'); WANT(Row(g_new) == g_new); WANT(AsWanted()); WANT(At<const void*>(g_new, 0) == g_class);   // the base once, then the class's own table
    for (int i = -8; i < (int)g_size + 64; ++i) { unsigned char wanted = i < 0 || i >= (int)g_size ? 0x5A : 0x33; if (i < 4 && i >= 0) continue; %sWANT((unsigned char)g_new[i] == wanted); }   // what the base left stays, nothing behind the object is touched
    Reset(); g_break = 1; int caught = 0; __try { Row(g_new); } __except (1) { ++caught; } WANT(caught == 1); WANT(At<unsigned long>(g_new, 0) == 0x5A5A5A5A);   // the base fails: no table
'''%(table,size,letter,checks))
CTOR('00c3cea0','CCodaEnvironment::CCodaEnvironment','The object base is built first, then the class table is stored and the last member (the reverb, +0x7C) is 0; everything else stays.','??_7CCodaEnvironment@@6B@',0x80,'o','if (i >= 0x7C && i < 0x80) wanted = 0; ')
CTOR('00c3d970','CCoda3DSource::CCoda3DSource','The source base is built first, then the class table is stored; everything else stays.','??_7CCoda3DSource@@6B@',0x1DC,'s','')
# ---- the unwind row 0x01215020 of CreateListener: HEAD's test runs the row's own object, which is the whole unit of CodaContext.cpp now; what the other functions name ends in Never
def unwind20():
    a='01215020'; t=head(a); u=[s for s in undefined(P+'/on/obj/00c3dcd0.obj') if s!='__fltused' and s not in CRT]
    bound=set(re.findall(r'/alternatename:([^=\n]+)=',t)); new=sorted(s for s in u if s not in bound); q='#pragma comment(linker, "/alternatename:??1CCodaListener@@UAE@XZ=_Never")\n'; assert t.count(q)==1
    z='CHECK(Run(1) == 0 && std::strcmp(g_log, "G") == 0);'; assert t.count(z)==1; t=t.replace(z,z+' CHECK(g_error == 0);')   # an empty list is no error
    write(a,t.replace(q,q+''.join('#pragma comment(linker, "/alternatename:%s=_Never")\n'%s for s in new))); print('01215020: %d names more end in Never; bound before but not open now: %s'%(len(new),sorted(bound-set(u))))
import re
unwind20()
