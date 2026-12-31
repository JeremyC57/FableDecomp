"""tB3.py : own-object tests of the five 06B rows whose text was changed by hand last (compiler-generated copy constructors, the inline GetScreenFadeOutAlpha, ReleaseData / ~CCountedPointer)."""
import os
exec(open(os.environ['S']+'/keep/ED6/e/tA2.py').read().split('# ---- deque storage')[0].replace('w/06A','w/06B'))
# ---- CEnginePrimitiveHandle(const CEnginePrimitiveHandle&), compiler-generated
T('0043f450','CEnginePrimitiveHandle::CEnginePrimitiveHandle(const CEnginePrimitiveHandle&)','@row@12',{'??3@':None,'??_GCBase':None,'??_GCEngine':None,'??1CBase':'@base_dtor@8','??0CBase':'@base_ctor@8'},
'''#pragma comment(linker, "/alternatename:_handle_table=??_7CEnginePrimitiveHandle@@6B@")
extern "C" void* handle_table[]; static int g_base;
extern "C" void* __fastcall base_ctor(void* t, void*) { ++g_base; return t; }
extern "C" void __fastcall base_dtor(void*, void*) { ++g_base; }
extern "C" unsigned long* __fastcall row(unsigned long* t, void*, const unsigned long* other);
''','''    static const unsigned long counts[] = { 1, 2, 7, 0x7fffffff };
    for (int with = 0; with < 2; ++with) for (int c = 0; c < 4; ++c) {
        ++g_case; unsigned long object[4] = { 0x11111111, counts[c], 0x22222222, 0x33333333 }, other[4] = { 0x44444444, 0, 0x55555555, 0x66666666 }, made[4] = { 0x77777777, 0x88888888, 0x99999999, 0xaaaaaaaa };
        other[1] = with ? (unsigned long)object : 0; g_base = 0;
        CHECK(row(made, 0, other) == made);
        CHECK(made[0] == (unsigned long)handle_table && made[1] == other[1] && made[2] == 0x99999999 && made[3] == 0xaaaaaaaa);
        CHECK(object[0] == 0x11111111 && object[1] == counts[c] + (with ? 1 : 0) && object[2] == 0x22222222 && object[3] == 0x33333333);
        CHECK(other[0] == 0x44444444 && other[1] == (with ? (unsigned long)object : 0) && other[2] == 0x55555555 && g_base == 0);
    }
''')
# ---- CDisplayEngine::GetScreenFadeOutAlpha
T('004364c0','CDisplayEngine::GetScreenFadeOutAlpha() const','@row@8',{'__ftol2':None,'?DELTA':'_g_delta'},
'''extern "C" const float g_delta = 0.0001f;   // DELTA_NOTIONAL_ZERO
extern "C" unsigned char __fastcall row(const void* t, void*);
static unsigned char g_engine[0x140];
struct Fade { unsigned char active, p1[3]; float in_time, out_time; unsigned char closing, opening, p2[2]; float open_timer, close_timer; unsigned char colour[4]; };   // +0xBC
''','''    static const float times[] = { 0.0f, 0.00005f, 1.0f, 2.0f, 5.0f }, parts[] = { 0.0f, 0.25f, 0.5f, 0.75f, 1.0f };
    for (int state = 0; state < 8; ++state) for (int in = 0; in < 5; ++in) for (int out = 0; out < 5; ++out) for (int p = 0; p < 5; ++p) {
        ++g_case; memset(g_engine, 0x5a, sizeof g_engine); Fade* f = (Fade*)(g_engine + 0xbc);
        f->active = (unsigned char)(state & 1); f->closing = (unsigned char)(state >> 1 & 1); f->opening = (unsigned char)(state >> 2 & 1);
        f->in_time = times[in]; f->out_time = times[out]; f->open_timer = times[in] * parts[p]; f->close_timer = times[out] * parts[4 - p];
        static const int bytes[] = { 0, 63, 127, 191, 255 }; int want;      // parts * 255, cut off
        if (f->opening) want = in < 2 ? 255 : bytes[p]; else if (f->closing) want = out < 2 ? 255 : bytes[4 - p]; else want = f->active ? 255 : 0;
        unsigned char before[sizeof g_engine]; memcpy(before, g_engine, sizeof before);
        CHECK(row(g_engine, 0) == want); CHECK(memcmp(before, g_engine, sizeof before) == 0);
    }
''')
# ---- CSubtitleRenderer::CEmbeddedHighlight(const CEmbeddedHighlight&), compiler-generated
T('00493617','CSubtitleRenderer::CEmbeddedHighlight::CEmbeddedHighlight(const CEmbeddedHighlight&)','@row@12',{'??0CWide':'@wide_copy@12','??1CWide':'@wide_dtor@8'},
'''static int g_copies, g_dtors; static const void *g_to, *g_from;
extern "C" void* __fastcall wide_copy(unsigned long* t, void*, const unsigned long* other) { ++g_copies; g_to = t; g_from = other; *t = ~*other; return t; }   // marked, so that a copied pointer is seen
extern "C" void __fastcall wide_dtor(void*, void*) { ++g_dtors; }
extern "C" void* __fastcall row(void* t, void*, const void* other);
struct Highlight { unsigned long text; long index; unsigned long x, y; unsigned char split, pad[3]; };
''','''    static const long indices[] = { 0, 1, -1, 0x12345678 }; static const unsigned long bits[] = { 0, 0x3f800000, 0x80000000, 0x7fa00001, 0xc2f6e979 };   // 0x7fa00001 is a signalling NaN
    for (int i = 0; i < 4; ++i) for (int x = 0; x < 5; ++x) for (int y = 0; y < 5; ++y) for (int s = 0; s < 2; ++s) {
        ++g_case; Highlight from, to[2]; memset(&from, 0x11, sizeof from); memset(to, 0xee, sizeof to); from.text = 0x00c0ffee; from.index = indices[i]; from.x = bits[x]; from.y = bits[y]; from.split = (unsigned char)s;
        Highlight kept = from; g_copies = g_dtors = 0;
        CHECK(row(&to[0], 0, &from) == &to[0]);
        CHECK(g_copies == 1 && g_dtors == 0 && g_to == &to[0].text && g_from == &from.text && to[0].text == ~from.text);
        CHECK(to[0].index == indices[i] && to[0].x == bits[x] && to[0].y == bits[y] && to[0].split == s && to[0].pad[0] == 0xee);
        for (unsigned k = 0; k < sizeof(Highlight); ++k) CHECK(((unsigned char*)&to[1])[k] == 0xee);
        CHECK(memcmp(&kept, &from, sizeof from) == 0);
    }
''')
OWN='''struct Element { void* table; long id, script; float scale; long rest[3]; };
struct Info { unsigned long count; void (__fastcall* destroy)(void*); void* data; };
'''
# ---- NPlayerGui::CDrawQuestInfo::AddElement
T('0064a3ed','NPlayerGui::CDrawQuestInfo::AddElement(CCountedPointer<CQuestInfoElement>)','@row@16',{'??3@':None,'?PClass@':'_g_manager'},OWN+
'''struct Node { Node* next; Node* prev; Element* data; Info* info; };
extern "C" { void* g_manager[2]; }   // CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass
static int g_deletes, g_destroys; void operator delete(void*) { ++g_deletes; } static void __fastcall Destroy(void*) { ++g_destroys; }
static unsigned char g_draw[0x80], g_quests[0x100]; static Node g_head, g_nodes[4]; static Element g_e[5]; static Info g_i[5];
extern "C" void __fastcall row(void* t, void*, Element* data, Info* info);   // the pointer comes by value
''','''    static const long ids[] = { -4, 0, 3, 11 }; static const float scales[] = { 0.0f, 10.0f, -10.0f, 40.0f }, scaled[] = { 0.0f, 7.0f, -7.0f, 28.0f };
    long quest[4] = { 73, 1, 2, 3 };
    for (int active = 0; active < 2; ++active) for (int n = 0; n <= 4; ++n) for (int r = 0; r < 4; ++r) for (int s = 0; s < 4; ++s) for (int counted = 0; counted < 3; ++counted) {
        ++g_case; memset(g_draw, 0x33, sizeof g_draw); memset(g_quests, 0x33, sizeof g_quests); g_manager[0] = g_quests; g_manager[1] = 0; *(long**)(g_quests + 0x88) = active ? quest : 0;
        *(Node**)(g_draw + 0x58) = &g_head; g_head.next = g_head.prev = &g_head; g_deletes = g_destroys = 0; long highest = 0;
        for (int i = 0; i < 5; ++i) { g_e[i].table = 0; g_e[i].id = i < 4 ? ids[(i + r) % 4] : 999; g_e[i].script = 500 + i; g_e[i].scale = i < 4 ? 1.0f : scales[s]; g_i[i].count = counted == 2 ? 6 : 1; g_i[i].destroy = Destroy; g_i[i].data = &g_e[i]; }
        for (int k = 0; k < n; ++k) { Node* q = &g_nodes[k]; q->data = &g_e[k]; q->info = &g_i[k]; q->next = &g_head; q->prev = g_head.prev; g_head.prev->next = q; g_head.prev = q; if (g_e[k].id > highest) highest = g_e[k].id; }
        Node* last = g_head.prev; row(g_draw, 0, &g_e[4], counted ? &g_i[4] : 0);
        Node* added = g_head.prev; CHECK(added != last && added != &g_head && added->next == &g_head && added->prev == last && last->next == added);
        CHECK(added->data == &g_e[4] && added->info == (counted ? &g_i[4] : 0));
        CHECK(g_i[4].count == (unsigned long)(counted == 2 ? 6 : 1));       // one reference more in the list, the parameter's own one given back
        CHECK(g_deletes == 0 && g_destroys == 0);
        CHECK(g_e[4].id == highest + 1 && g_e[4].script == (active ? 73 : 504) && g_e[4].scale == scaled[s]);
        for (int m = 0; m < 4; ++m) CHECK(g_e[m].id == ids[(m + r) % 4] && g_e[m].script == 500 + m && g_e[m].scale == 1.0f && g_i[m].count == (unsigned long)(counted == 2 ? 6 : 1));
        free(added);
    }
''')
# ---- std::list<CCountedPointer<CQuestInfoElement> >::erase
T('00655eea','std::list<CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElement> >::erase(iterator)','@row@16',{'??3@':None},OWN.split('\n')[0].replace('struct Element','struct Unused')+'\n'+OWN.split('\n')[1]+
'''
struct Node { Node* next; Node* prev; void* data; Info* info; };
static char g_log[32]; static int g_l; static void Log(char c) { if (g_l < 31) g_log[g_l++] = c; g_log[g_l] = 0; }
static Node *g_head, g_nodes[4]; static Info g_i[4]; static int g_data[4]; static int g_bad; static Node* g_at;
extern "C" void __cdecl free(void* p) { if (p == g_at) { Log('n'); if (g_at->data || g_at->info) ++g_bad; } }   // the program's only free: the node's pointer must be cleared before
void operator delete(void* p) { Log('i'); if (p != g_at->info) ++g_bad; }
static void __fastcall Destroy(void* p) { Log('d'); if (p != g_i[g_at - g_nodes].data) ++g_bad; }
extern "C" Node** __fastcall row(Node** list, void*, Node** result, Node* at);
''','''    for (int n = 1; n <= 3; ++n) for (int at = 1; at <= n; ++at) for (int count = 0; count < 4; ++count) {     // g_nodes[0] is the sentinel; count 0: a pointer without a count block
        ++g_case; for (int i = 0; i <= n; ++i) { g_nodes[i].next = &g_nodes[(i + 1) % (n + 1)]; g_nodes[i].prev = &g_nodes[(i + n) % (n + 1)]; g_i[i].count = count ? count : 9; g_i[i].destroy = Destroy; g_i[i].data = &g_data[i]; g_nodes[i].data = &g_data[i]; g_nodes[i].info = count ? &g_i[i] : 0; }
        g_head = &g_nodes[0]; g_at = &g_nodes[at]; g_l = g_bad = 0; g_log[0] = 0; Node* result = 0; Node *before = g_at->prev, *after = g_at->next;
        CHECK(row(&g_head, 0, &result, g_at) == &result);
        CHECK(result == after && before->next == after && after->prev == before && g_head == &g_nodes[0]);
        CHECK(strcmp(g_log, count == 1 ? "din" : "n") == 0 && g_bad == 0);
        CHECK(g_i[at].count == (unsigned long)(count ? count - 1 : 9));
        for (int j = 0; j <= n; ++j) if (j != at) CHECK(g_i[j].count == (unsigned long)(count ? count : 9) && g_nodes[j].data == &g_data[j] && g_nodes[j].info == (count ? &g_i[j] : 0));
    }
''')
