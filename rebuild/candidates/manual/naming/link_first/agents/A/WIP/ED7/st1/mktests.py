"""mktests.py : the new tests of the kit (008a86c0, 00c1a370 on the row's object; 00cb2f80 00cb3420 0040ec50 0053e880 include the row's source)"""
import os,re,subprocess,glob
W=os.environ['W'].rstrip('/')+'/'; K=os.path.dirname(os.path.abspath(__file__)); D='rebuild/tests/00/'
def name(a): return glob.glob(W+D+'*/*_%s_test.cpp'%a)[0][len(W):]
def head(p): return subprocess.run(['git','show','HEAD:'+p],cwd=W,capture_output=True,check=True).stdout.decode()
def put(a,t): p=K+'/st/'+name(a); os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w',newline='\n').write(t)
# ---- 008a86c0
src=open(glob.glob(K+'/st/rebuild/src/compiled/00/8a/*_008a86c0.cpp')[0]).read()
i=src.index('void __cdecl operator delete(void* p);'); j=src.index('\nlong CGameScriptInterface::GetAllCreaturesInAreaWithScriptName'); pre=src[i:j]
st=head(glob.glob(W+D+'d6/*_00d6bac0_test.cpp')[0][len(W):]).split('\n'); S=[l[7:] for l in st if re.match(r'inline .*CScriptThing::\w+\(.*\{ abort\(\); \}$',l)]
S+=['CCharString CScriptThing::GetDataString() const { abort(); }','const C3DVector& CScriptThing::GetPos() const { abort(); }']
MAIN=r'''
// ---- the functions that the object calls
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
static int g_copies, g_stringDtors, g_compares, g_fail, g_reserves, g_overflows, g_filterCalls; static unsigned long g_reserveArg;
static void Check(bool ok, int line) { if (!ok && !g_fail) { g_fail = 1; printf("008a86c0 FAIL line %d\n", line); } }
#define CHECK(x) Check((x), __LINE__)
CCharString::CCharString(const CCharString& other) { *(void**)this = *(void* const*)&other; ++g_copies; }
CCharString::~CCharString() { ++g_stringDtors; }
template <> bool CBasicString<char>::operator==(const char* text) const { ++g_compares; return strcmp(*(const char* const*)this, text) == 0; }
const int kThings = 40, kMaps = 3, kSide = 64;
static char g_thing[kThings][sizeof(CThingAICreature)]; static long g_imp[kThings]; static CCPPointerInfo* g_info[kThings]; static long g_infoRoom[kThings][3];
static CThing* Thing(int i) { return reinterpret_cast<CThing*>(g_thing[i]); }
static int IndexOf(const void* p) { int i = ((const char*)p - g_thing[0]) / (int)sizeof(g_thing[0]); CHECK(i >= 0 && i < kThings && p == g_thing[i]); return i; }
static const void* g_names[kThings];
CScriptThing CThing::GetScriptThing() const
{
    int i = IndexOf(this); CScriptThing r; ((long*)&r)[1] = (long)&g_imp[i]; ((long*)&r)[2] = (long)g_infoRoom[i]; ++g_infoRoom[i][0]; return r;
}
bool CThingFilter_HasScriptName::operator()(const CThing& thing) const { ++g_filterCalls; return g_names[IndexOf(&thing)] == *(void* const*)this; }
void std::vector<CScriptThing>::reserve(unsigned int n)
{
    ++g_reserves; g_reserveArg = n; if (n <= (unsigned int)(_M_end_of_storage - _M_start)) return;
    unsigned int have = size(); CScriptThing* p = (CScriptThing*)malloc(n * 12); memcpy(p, _M_start, have * 12); free(_M_start); _M_start = p; _M_finish = p + have; _M_end_of_storage = p + n;
}
void std::vector<CScriptThing>::_M_insert_overflow(CScriptThing* position, const CScriptThing& x, const __false_type&, unsigned int fill_len, bool atend)
{
    ++g_overflows; CHECK(position == _M_finish && fill_len == 1 && atend && _M_finish == _M_end_of_storage);
    unsigned int have = size(); CScriptThing* p = (CScriptThing*)malloc((have * 2 + 1) * 12); memcpy(p, _M_start, have * 12); free(_M_start);
    new (p + have) CScriptThing(x); _M_start = p; _M_finish = p + have + 1; _M_end_of_storage = p + have * 2 + 1;
}
// the map search: three maps with two layers of cells, and things that stand in one or more cells
unsigned long CThingSearchTools::NoLookups, CThingSearchTools::NoThingsScanned, CThingSearchTools::SearchID;
namespace NThingMap { long MaxLayers; extern const CLayerInfo LayerInfo[2] = { { 16, 2 }, { 64, 4 } }; }
#pragma comment(linker, "/merge:.rdata=.data")
static const long kShift[2] = { 2, 4 };
static NThingMap::CMapwhoLevelInfo g_level[kMaps][2]; static NThingMap::CThingMapCell g_cells[kMaps][2][kSide * kSide]; static long g_cellVec[kMaps][2][3], g_mapRoom[kMaps][13];
static NThingMap::CThingMap* g_give[kMaps]; static int g_gives, g_lookups; static C2DBoxI g_asked; static long g_offset[kMaps][2];
struct SPlace { int map, layer; long x, y; int thing; NThingMap::CMapwhoNode node; }; static SPlace g_place[200]; static int g_places; static char g_who[kThings][sizeof(CTCMapwho)];
static bool Same(const C2DBoxI& a, const C2DBoxI& b) { return a.TLX == b.TLX && a.TLY == b.TLY && a.BRX == b.BRX && a.BRY == b.BRY; }
void CThingSearchTools::GetAllThingMapsInArea(const C2DBoxI& area, std::vector<NThingMap::CThingMap*>& maps) const
{
    ++g_lookups; g_asked = area; CHECK(maps.empty() && &maps == &AreaMaps);
    for (int i = 0; i < g_gives; ++i) maps.push_back(g_give[i]);
}
static C2DBoxI Local(int m, const C2DBoxI& a)
{
    long side = kSide << kShift[0]; C2DBoxI r; r.TLX = a.TLX - g_offset[m][0]; r.TLY = a.TLY - g_offset[m][1]; r.BRX = a.BRX - g_offset[m][0]; r.BRY = a.BRY - g_offset[m][1];
    if (r.TLX < 0) r.TLX = 0; if (r.TLY < 0) r.TLY = 0; if (r.TLX > side) r.TLX = side; if (r.TLY > side) r.TLY = side; if (r.BRX > side) r.BRX = side; if (r.BRY > side) r.BRY = side; if (r.BRX < r.TLX) r.BRX = r.TLX; if (r.BRY < r.TLY) r.BRY = r.TLY; return r;
}
C2DBoxI CThingSearchTools::ClipAndConvertWorldMapAreaToLocalArea(const NThingMap::CThingMap& map, const C2DBoxI& area) const
{
    CHECK(Same(area, g_asked)); return Local(((long*)&map - g_mapRoom[0]) / 13, area);
}
static unsigned g_seed = 12345; static long Random(long n) { g_seed = g_seed * 1103515245u + 12345u; return (long)(g_seed >> 16 & 0x7fff) % n; }
static void Put(SPlace& p)
{
    NThingMap::CThingMapCell& c = g_cells[p.map][p.layer][p.y * (kSide >> (p.layer * 2)) + p.x];
    p.node.PMapwho = (CTCMapwho*)g_who[p.thing]; p.node.PNext = 0; NThingMap::CMapwhoNode** q = &c.PFirstNode; while (*q) q = &(*q)->PNext; *q = &p.node;
}
int main()
{
    NThingMap::MaxLayers = 2;
    static char gsiRoom[sizeof(CGameScriptInterface)], worldRoom[sizeof(CWorld)], toolsRoom[sizeof(CThingSearchTools)];
    CGameScriptInterface* gsi = (CGameScriptInterface*)gsiRoom; CWorld* world = (CWorld*)worldRoom; gsi->World = world;
    *(void**)&world->PThingSearchTools_ptr = toolsRoom;
    static const char* const text[4] = { "", "GUARD", "TRADER", "NOBODY" }; static long data[4][4]; void* names[5] = { 0, 0, 0, 0, 0 };
    for (int t = 0; t < 4; ++t) { data[t][0] = (long)text[t]; names[t + 1] = data[t]; }      // names[0]: a string without data
    long total = 0, empties = 0;
    for (int run = 0; run < 400 && !g_fail; ++run) {
        memset(g_thing, 0, sizeof(g_thing)); memset(g_cells, 0, sizeof(g_cells)); memset(g_who, 0, sizeof(g_who)); g_places = 0;
        unsigned long id = CThingSearchTools::SearchID = Random(1000) + 1;
        for (int i = 0; i < kThings; ++i) {
            static const unsigned long flags[6] = { 0x1f, 0x1f, 0xff, 0x0f, 0x1e, 0x21f }; *(unsigned long*)(g_thing[i] + 0x6c) = flags[Random(6)]; g_names[i] = names[2 + Random(2)];
            CTCMapwho* w = (CTCMapwho*)g_who[i]; *(CThing**)(&w->GetParentThing() ? 0 : g_who[i] + PARENT) = Thing(i); w->SetSearchID(id - Random(2)); g_infoRoom[i][0] = 1;
            for (int n = 1 + Random(4), m = Random(kMaps), l = Random(2); n--; ) { SPlace& p = g_place[g_places++]; p.map = m; p.layer = l; p.thing = i; long s = kSide >> (l * 2); p.x = Random(s); p.y = Random(s); Put(p); }
        }
        g_gives = Random(kMaps + 1); int first = Random(kMaps);
        for (int m = 0; m < kMaps; ++m) {
            g_offset[m][0] = m * 200 - 200; g_offset[m][1] = Random(100) - 50; g_give[m] = (NThingMap::CThingMap*)g_mapRoom[(first + m) % kMaps];
            for (int l = 0; l < 2; ++l) { g_level[m][l].Extents.X = g_level[m][l].Extents.Y = kSide >> (l * 2); g_cellVec[m][l][0] = (long)g_cells[m][l]; g_cellVec[m][l][1] = g_cellVec[m][l][2] = (long)(g_cells[m][l] + kSide * kSide); }
            g_mapRoom[m][1] = (long)g_level[m]; g_mapRoom[m][2] = g_mapRoom[m][3] = (long)(g_level[m] + 2); g_mapRoom[m][5] = (long)g_cellVec[m]; g_mapRoom[m][6] = g_mapRoom[m][7] = (long)(g_cellVec[m] + 2);
        }
        C3DVector pos; pos.X = (float)(Random(600) - 200) + (float)Random(100) / 100.0f; pos.Y = (float)(Random(300) - 50) - (float)Random(100) / 100.0f; pos.Z = 5.0f;
        float radius = run % 7 ? (float)Random(150) + 0.75f : 0.5f; long r = (long)radius, x = (long)pos.X, y = (long)pos.Y;
        C2DBoxI want; want.TLX = x - r; want.TLY = y - r; want.BRX = x + r; want.BRY = y + r;
        int named = run % 5; void* name = names[named]; bool all = named < 2;
        // what the search must give: each thing once, where its first node in the order map, layer, row, column, list stands inside the box
        int expect[kThings], count = 0, asked = 0; bool seen[kThings]; memset(seen, 0, sizeof(seen));
        for (int g = 0; g < g_gives; ++g) { int m = (first + g) % kMaps; C2DBoxI b = Local(m, want);
            for (int l = 0; l < 2; ++l) { long s = kShift[l], x0 = b.TLX >> s, y0 = b.TLY >> s, x1 = (b.BRX + (1 << s) - 1) >> s, y1 = (b.BRY + (1 << s) - 1) >> s;
                for (long cy = y0; cy < y1; ++cy) for (long cx = x0; cx < x1; ++cx) for (int p = 0; p < g_places; ++p) { const SPlace& q = g_place[p];
                    if (q.map != m || q.layer != l || q.x != cx || q.y != cy || seen[q.thing] || ((CTCMapwho*)g_who[q.thing])->GetSearchID() > id) continue;
                    seen[q.thing] = true; if ((Thing(q.thing)->GetTypeFlags() & 0x1f) != 0x1f) continue; if (!all) { ++asked; if (g_names[q.thing] != name) continue; } expect[count++] = q.thing; } } }
        std::vector<CScriptThing> out; memset(&out, 0, sizeof(out)); int before = Random(3);
        out._M_start = out._M_finish = (CScriptThing*)malloc(3 * 12); out._M_end_of_storage = out._M_start + before; for (int b = 0; b < before; ++b) { new (out._M_finish) CScriptThing(Thing(b)->GetScriptThing()); ++out._M_finish; }
        g_copies = g_stringDtors = g_compares = g_reserves = g_overflows = g_filterCalls = g_lookups = 0; CThingSearchTools::NoLookups = run; CThingSearchTools::NoThingsScanned = 77;
        long got = gsi->CGameScriptInterface::GetAllCreaturesInAreaWithScriptName(*(CCharString*)&name, pos, radius, out);
        CHECK(Same(g_asked, want) && g_lookups == 1); CHECK(CThingSearchTools::NoLookups == (unsigned long)run + 1 && CThingSearchTools::NoThingsScanned == 0 && CThingSearchTools::SearchID == id + 1);
        CHECK(g_compares == (name ? 1 : 0) && g_copies == (all ? 0 : 1) && g_stringDtors == g_copies && g_filterCalls == asked);
        CHECK(((long*)toolsRoom)[3] == ((long*)toolsRoom)[4]);
        CHECK(got == (count ? before + count : 0) && (int)out.size() == before + count && g_reserves == (count ? 1 : 0) && (!count || g_reserveArg == (unsigned long)count));
        for (int e = 0; e < count && !g_fail; ++e) { long* s = (long*)&out._M_start[before + e]; CHECK(s[1] == (long)&g_imp[expect[e]] && s[2] == (long)g_infoRoom[expect[e]]); }
        for (int i2 = 0; i2 < kThings; ++i2) { int refs = 1; for (int o = 0; o < (int)out.size(); ++o) refs += ((long*)&out._M_start[o])[2] == (long)g_infoRoom[i2]; CHECK(g_infoRoom[i2][0] == refs); }
        for (int p2 = 0; p2 < g_places; ++p2) if (seen[g_place[p2].thing]) CHECK(((CTCMapwho*)g_who[g_place[p2].thing])->GetSearchID() == id + 1);
        total += count; empties += count == 0; free(out._M_start);
    }
    CHECK(total > 500 && empties > 20 && empties < 300);
    if (g_fail) return 1;
    printf("008a86c0_TEST PASS\n"); return 0;
}
'''
MAIN=MAIN.replace("*(CThing**)(&w->GetParentThing() ? 0 : g_who[i] + PARENT) = Thing(i);","*(CThing**)(g_who[i] + 4) = Thing(i);").replace('#pragma comment(linker, "/merge:.rdata=.data")\n','')
put('008a86c0','''// Behaviour test for CGameScriptInterface::GetAllCreaturesInAreaWithScriptName (0x008A86C0), on the row's own object: it holds the function and both searches
// (0x008AD710 for an empty name, 0x008AD950 with the name filter). 400 runs with 40 things in the cells of three maps, two layers each: the box around the
// position, each thing once and in the order of the cells, the type mask of an AI creature, the name filter with its string copy, the counters of the search,
// the script things behind those that are in the vector already, and their reference counts. The classes come from the same headers as in the row.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
'''+pre+'''
// ---- CScriptThing's class table needs these; nothing calls them
'''+'\n'.join(S)+'\n'+MAIN)
# ---- 00c1a370
put('00c1a370',r'''// Behaviour test for PKCDefaultFileManager::CloseFile (0x00C1A370), on the row's own object: it holds the function and the bodies of the map's Find 0x00C1AE50 and
// Remove 0x00C1B7D0 and of the allocator's Release 0x00C1B1E0. 600 runs on search trees of up to 24 files: an unknown key traces line 65 and changes nothing; a known
// file loses one reference; on the last one its node leaves the tree (the links, the parents, the successor's key and value, the repair call for a black node), the
// node goes to the allocator, the handle is closed and the record deleted; a count of zero traces line 68 and breaks before it wraps.
#include "libpk/PKCProtectionInstance.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void*, int, int, const char*);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);
extern "C" __declspec(dllimport) int __stdcall GetHandleInformation(void*, unsigned long*);
static int g_fail; static void Check(bool ok, int line) { if (!ok && !g_fail) { g_fail = 1; printf("00c1a370 FAIL line %d\n", line); } }
#define CHECK(x) Check((x), __LINE__)
struct SOpenFile { void* m_hFile; unsigned long m_refCount; };
struct PKCTRRedblackMapNode { PKCTRRedblackMapNode* Left; PKCTRRedblackMapNode* Right; PKCTRRedblackMapNode* Parent; long Colour; unsigned long Key; void* Value; };
class CMapNodeAllocator { public: virtual void Free(void* node); virtual void* Allocate(); };
class PKCTRRedblackMap { public: CMapNodeAllocator* PAllocator; PKCTRRedblackMapNode Sentinel; PKCTRRedblackMapNode* Root; PKCTRRedblackMapNode* LastFound; void DeleteFixup(PKCTRRedblackMapNode* x); };
struct PKCDefaultFileManager { void* m_vtable; unsigned char m_section[0x18]; CMapNodeAllocator* m_pNodeAllocator; PKCTRRedblackMap m_files; void CloseFile(unsigned long key); };
typedef PKCTRRedblackMapNode Node;
// ---- what the object calls: each one writes a letter into the protocol
static char g_log[64]; static int g_logged; static void Log(char c) { if (g_logged < 63) g_log[g_logged++] = c; g_log[g_logged] = 0; }
static void* g_lock; static Node* g_freed; static Node* g_repaired; static Node* g_repairedParent; static void* g_deleted; static void* g_watched; static char g_text[300];
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* section) { g_lock = section; Log('L'); }
PKCProtectionInstance::~PKCProtectionInstance() { Log('U'); }
void CMapNodeAllocator::Free(void* node) { g_freed = (Node*)node; Log('F'); }
void* CMapNodeAllocator::Allocate() { Log('?'); return 0; }
void PKCTRRedblackMap::DeleteFixup(Node* x) { g_repaired = x; g_repairedParent = x->Parent; Log('R'); }
void __cdecl operator delete(void* p) { if (p == g_watched && p) { g_deleted = p; Log('D'); } else free(p); }
char* _afxPchNil = g_text;
class CString { public: char* m_pBuffer; CString& __fastcall operator<<(const char* text); CString& __fastcall operator<<(long value); ~CString(); };
CString& CString::operator<<(const char* text) { strcat(m_pBuffer, text); return *this; }
CString& CString::operator<<(long value) { sprintf(m_pBuffer + strlen(m_pBuffer), "%ld", value); return *this; }
CString::~CString() { Log('~'); }
struct CDebugBreak { CDebugBreak(); }; CDebugBreak::CDebugBreak() { Log('B'); }
static char g_hooked[300]; static void __fastcall Hook(const char* message) { strcpy(g_hooked, message); Log('H'); }
void (__fastcall* g_pfnAssertHook)(const char*);
// ---- the tree
static PKCDefaultFileManager g_mgr; static Node g_node[24], g_before[24]; static SOpenFile g_file[24]; static CMapNodeAllocator g_alloc;
static unsigned g_seed = 7; static long Random(long n) { g_seed = g_seed * 1103515245u + 12345u; return (long)(g_seed >> 16 & 0x7fff) % n; }
static Node* Nil() { return &g_mgr.m_files.Sentinel; }
static void Insert(Node* z)
{
    Node* p = 0; Node** q = &g_mgr.m_files.Root; while (*q != Nil()) { p = *q; q = z->Key < p->Key ? &p->Left : &p->Right; }
    *q = z; z->Left = z->Right = Nil(); z->Parent = p;
}
static int Walk(Node* n, Node* parent, Node** out, int k) { if (n == Nil()) return k; CHECK(n->Parent == parent); if (k > 24) return k; k = Walk(n->Left, n, out, k); out[k++] = n; return Walk(n->Right, n, out, k); }
static bool Open(void* h) { unsigned long f; return GetHandleInformation(h, &f) != 0; }
int main()
{
    int removed = 0, two = 0, unknown = 0, zero = 0;
    for (int run = 0; run < 600 && !g_fail; ++run) {
        memset(&g_mgr, 0, sizeof(g_mgr)); g_mgr.m_files.PAllocator = &g_alloc; g_mgr.m_files.Root = Nil(); Nil()->Left = Nil()->Right = Nil(); int n = run % 25;
        for (int i = 0; i < n; ++i) {
            bool again; do { g_node[i].Key = (unsigned long)Random(100) * 42000000u; again = false; for (int j = 0; j < i; ++j) again |= g_node[j].Key == g_node[i].Key; } while (again);
            g_node[i].Colour = Random(2); g_node[i].Value = &g_file[i]; g_file[i].m_hFile = (void*)(0x7000 + i); g_file[i].m_refCount = Random(3); Insert(&g_node[i]);
        }
        Node* order[32]; int count = Walk(g_mgr.m_files.Root, 0, order, 0); CHECK(count == n);
        int at = n ? Random(n + 1) : 0; bool known = at < n; unsigned long key = known ? order[at]->Key : 4200000001u; g_mgr.m_files.LastFound = n ? order[Random(n)] : 0;
        SOpenFile* file = known ? (SOpenFile*)order[at]->Value : 0; unsigned long refs = file ? file->m_refCount : 0; void* h = 0; if (refs == 1) h = file->m_hFile = CreateEventA(0, 0, 0, 0);
        bool hook = run % 3 != 0; g_pfnAssertHook = hook ? Hook : 0; g_logged = 0; g_log[0] = g_text[0] = g_hooked[0] = 0; g_freed = g_repaired = g_repairedParent = 0; g_deleted = 0; g_watched = file;
        Node* last = g_mgr.m_files.LastFound; memcpy(g_before, g_node, sizeof(g_node)); Node* z = known ? order[at] : 0; Node* y = z; Node* x = 0; Node* xp = 0;
        if (z) { if (z->Left != Nil() && z->Right != Nil()) y = order[at + 1]; x = y->Left != Nil() ? y->Left : y->Right; xp = y->Parent; } long colour = y ? y->Colour : 1; SOpenFile nextFile = { 0, 0 }; if (at + 1 < n) nextFile = *(SOpenFile*)order[at + 1]->Value;
        g_mgr.CloseFile(key);
        CHECK(g_lock == g_mgr.m_section); CHECK(CloseHandle(h) == 0 || !h || refs != 1); Node* now[32]; int left = Walk(g_mgr.m_files.Root, 0, now, 0);
        if (!known) { ++unknown; CHECK(!strcmp(g_log, hook ? "LH~U" : "L~U")); CHECK(!strcmp(g_text, ".\\PKCDefaultFileManager.cpp(65) : something has gone wrong here\n") && (!hook || !strcmp(g_hooked, g_text))); CHECK(g_mgr.m_files.LastFound == last && !memcmp(g_before, g_node, sizeof(g_node)) && left == n); continue; }
        if (refs != 1) {
            CHECK(file->m_refCount == refs - 1 && g_mgr.m_files.LastFound == z && !memcmp(g_before, g_node, sizeof(g_node)) && left == n && !g_deleted);
            if (refs) CHECK(!strcmp(g_log, "LU") && !g_text[0]);
            else { ++zero; CHECK(!strcmp(g_log, hook ? "LH~BU" : "L~BU")); CHECK(!strcmp(g_text, ".\\PKCDefaultFileManager.cpp(68) : Reference count for file out of sync\n") && (!hook || !strcmp(g_hooked, g_text))); }
            continue;
        }
        ++removed; two += y != z; CHECK(!strcmp(g_log, colour == 0 ? "LRFDU" : "LFDU") && !g_text[0]); CHECK(left == n - 1 && g_mgr.m_files.LastFound == 0 && g_freed == y && g_deleted == file && file->m_refCount == 0);
        CHECK(colour != 0 || (g_repaired == x && g_repairedParent == (xp == y ? 0 : xp)));
        for (int i3 = 0, o = 0; i3 < n; ++i3) { if (i3 == at) continue; Node* w = now[o++]; CHECK(w == (i3 == at + 1 && y != z ? z : order[i3])); CHECK(w->Key == g_before[order[i3] - g_node].Key && w->Value == g_before[order[i3] - g_node].Value && w->Colour == g_before[w - g_node].Colour); }
    }
    CHECK(removed > 100 && two > 20 && unknown > 20 && zero > 50);
    if (g_fail) return 1;
    printf("00c1a370_TEST PASS\n"); return 0;
}
''')
# ---- 00cb48a0, 00cb2590: DrawImeIndicator stands in the unit now; the tests count its fan instead of a stand-in of their own
OLD='void __fastcall DrawImeIndicator(){++indicatorCalls;}\n'
NEW="""// DrawImeIndicator 0x00CB2F80 is a static of the unit: what it reads, and the fan it draws once per call (no symbol font here)
DWORD g_dwState,swirl;double lastSwirl;LPCTSTR g_pszIndicatior;LPCTSTR g_aszIndicator[1];
static void __fastcall FixtureDrawFans(const IMEUI_VERTEX*,UINT count){assert(count==16);++indicatorCalls;}
void (__fastcall *ImeUiCallback_DrawFans)(const IMEUI_VERTEX*,UINT)=FixtureDrawFans;
"""
for a in ('00cb48a0','00cb2590'):
    t=head(name(a)); assert t.count(OLD)==1; t=t.replace(OLD,NEW); g='#ifndef _MSC_VER\n#define __fastcall\n'; assert t.count(g)==1; put(a,t.replace(g,'#ifndef _MSC_VER\n#define __cdecl\n#define __fastcall\n'))
# ---- 00cb2f80: the unit's own DrawImeIndicator; HEAD's checks stay as they are, more behind them
t=head(name('00cb48a0')); L=t.split('\n'); i=next(k for k,l in enumerate(L) if l.startswith('#define FABLE_TEST_IMEUI_PLATFORM')); j=next(k for k,l in enumerate(L) if l.startswith('#undef FABLE_TEST_IMEUI_PLATFORM')); inc='\n'.join(L[i:j+1])
o=head(name('00cb2f80')); a=o.index('static IMEUI_VERTEX fan[16];'); tail=o[a:]; END=' puts("00cb2f80_TEST PASS");return 0;\n'; assert tail.count(END)==1
MORE=""" // the two heights of the symbol, its colours, the angle of every point, and the place of the text with odd sizes
 stage=15;reset();gSkinIME.symbolHeight=31;DrawImeIndicator();check(fan[0].sx==-15.5f+200+31+4&&fan[0].sy==80.0f-15);
 for(int n=1;n<16;++n){const double a=2.0*3.1415926*(n-1)/14.0;check(fabs(fan[n].sx-(fan[0].sx+cos(a)*15.5))<0.001&&fabs(fan[n].sy-(fan[0].sy+sin(a)*15.5))<0.001);}
 stage=16;reset();g_dwState=1;swirl=3;tick=100;DrawImeIndicator();check(swirl==3);
 for(int m=1;m<16;++m){const double a=2.0*3.1415926*(m-1+3)/14.0;check(fabs(fan[m].sx-(fan[0].sx+cos(a)*12))<0.001&&fabs(fan[m].sy-(fan[0].sy+sin(a)*12))<0.001);}
 stage=17;for(int w=0;w<3;++w){reset();g_screenWidth=227+w;DrawImeIndicator();check(fan[0].sx==(w==0?84.0f:216.0f));}
 stage=18;reset();gSkinIME.symbolTranslucence=255;g_dwState=2;gSkinIME.symbolColor=0x10;gSkinIME.symbolColorOff=0x20;DrawImeIndicator();check(fan[0].color==0xffffffffU&&fan[7].color==0xff000010U);
 stage=19;reset();gSkinIME.symbolTranslucence=1;gSkinIME.symbolColor=0x10;gSkinIME.symbolColorOff=0x20;DrawImeIndicator();check(fan[0].color==0x01ffffffU&&fan[15].color==0x01000020U&&swirl==0);
 stage=20;for(int h=0;h<256;h+=5){reset();TestFont z;gSkinIME.symbolFont=&z;gSkinIME.symbolHeight=(BYTE)h;g_dwState=1;g_hklCurrent=(HKL)(size_t)(h&1?0x412:0x404);DrawImeIndicator();
  float want=h*0.625f;if(h&1)want*=0.8f;check(z.height==(UINT)(want*(96.0f/72.0f))&&z.color==0x80123456U&&z.x==(int)fan[0].sx-4&&z.y==(int)fan[0].sy-6);}
"""
tail=tail.replace(END,MORE+END)
STUB="""// ---- the rest of ImeUi.cpp needs these to link; only DrawImeIndicator runs here
bool g_bReadingWindow,g_bHorizontalReading,g_bInsertMode,bIsSendingKeyMessage,g_bImeEnabled,g_bCaretDraw;
DWORD g_bDisableImeCompletely,g_dwIMELevel,g_dwIMELevelSaved,g_IMECursorBytes,g_IMECursorChars;int g_iReadingError;HWND g_hwndCurr;HIMC g_himcOrg;
TCHAR g_szCompositionString[256],g_szCandidate[10][256],g_szReadingString[32],g_szMultiLineCompString[256];BYTE g_szCompAttrString[256];_SkinCompStr gSkinCompStr;UINT g_uCaretBlinkLast,g_uCaretBlinkTime;
extern "C" {
int __stdcall FixturelstrlenW(const unsigned short*){abort();return 0;} unsigned short* __stdcall FixturelstrcpyW(unsigned short*,const unsigned short*){abort();return 0;}
unsigned short* __stdcall FixturelstrcatW(unsigned short*,const unsigned short*){abort();return 0;} HIMC __stdcall FixtureImmGetContext(HWND){abort();return 0;}
int __stdcall FixtureImmReleaseContext(HWND,HIMC){abort();return 0;} HWND __stdcall FixtureImmGetDefaultIMEWnd(HWND){abort();return 0;}
int __stdcall FixtureImmGetConversionStatus(HIMC,DWORD*,DWORD*){abort();return 0;} int __stdcall FixtureImmSetConversionStatus(HIMC,DWORD,DWORD){abort();return 0;}
short __stdcall FixtureGetAsyncKeyState(int){abort();return 0;} HWND __stdcall FixtureGetFocus(){abort();return 0;}
int __stdcall FixturePostMessageA(HWND,UINT,WPARAM,LPARAM){abort();return 0;} LRESULT __stdcall FixtureSendMessageA(HWND,UINT,WPARAM,LPARAM){abort();return 0;}
}
LONG (__stdcall* _ImmGetCompositionString)(HIMC,DWORD,void*,DWORD);DWORD (__fastcall* _GetCandidateList)(HIMC,DWORD,LPCANDIDATELIST*);void (__fastcall* _SendCompString)();
LRESULT (__stdcall* _SendMessage)(HWND,UINT,WPARAM,LPARAM);void (__fastcall* ImeUiCallback_Free)(void*);void (__fastcall* ImeUiCallback_DrawRect)(int,int,int,int,DWORD);
void __fastcall CheckToggleState(){abort();} void __fastcall SetImeApi(){abort();} void __fastcall ImeUi_FinalizeString(bool){abort();} void __fastcall SetCompStringColor(){abort();}
DWORD __stdcall GetImeId(UINT){abort();return 0;} void __stdcall GetReadingString(HWND){abort();}
// ---- what DrawImeIndicator reads and calls
DWORD g_dwState;IMEUI_APPEARANCE gSkinIME;CompStringAttribute g_CaretInfo;UINT g_screenWidth,g_screenHeight;DWORD swirl;double lastSwirl;
static const unsigned short offText[]={65,0},onText[]={0x3042,0};LPCTSTR g_pszIndicatior=onText;LPCTSTR g_aszIndicator[]={offText};
static DWORD tick;static int tickCalls,fanCalls;
extern "C" DWORD __stdcall FixtureGetTickCount(){++tickCalls;return tick;}
"""
put('00cb2f80',"""// Behaviour test for DrawImeIndicator (0x00CB2F80), a static of ImeUi.cpp: the test includes the row's unit (the file of 0x00CB48A0) and calls it directly.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#ifndef _MSC_VER
#define __cdecl
#define __fastcall
#define __stdcall
#endif
"""+inc+"""
extern "C" double __cdecl fabs(double);
static int stage;
static void check(bool yes) {if(!yes){fprintf(stderr,"stage %d failed\\n",stage);exit(1);}}
"""+STUB+tail)
# ---- 00cb3420: the unit's own GetReadingWindowOrientation, with the registry and the string functions replaced
o=head(name('00cb3420')); a=o.index('int main()'); b=o.index('static int g_fail'); body=o[b:]
PRE="""// Behaviour test for GetReadingWindowOrientation (0x00CB3420), a static of ImeUi.cpp: the test includes the row's unit (the file of 0x00CB4340), with the registry and the
// string functions replaced, and calls it directly.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <malloc.h>
#include <excpt.h>
#define dllimport
#define __declspec(x)
#define lstrcpyA FixtureStrcpyA
#define lstrcatA FixtureStrcatA
#define lstrcatW FixtureStrcatW
#define lstrlenW FixtureStrlenW
#define MultiByteToWideChar FixtureMultiByteToWideChar
#define RegOpenKeyExA FixtureRegOpenKeyExA
#define RegQueryValueExA FixtureRegQueryValueExA
#define RegCloseKey FixtureRegCloseKey
#include "../src/compiled/00/cb/global_00cb4340_00cb4340.cpp"
// ---- the rest of the unit needs these to link; only GetReadingWindowOrientation runs here
extern "C" HIMC __stdcall ImmGetContext(HWND) { std::abort(); return 0; }
extern "C" BOOL __stdcall ImmReleaseContext(HWND, HIMC) { std::abort(); return 0; }
extern "C" int __stdcall MultiByteToWideChar(UINT, DWORD, const char*, int, LPWSTR, int) { std::abort(); return 0; }
extern "C" int __stdcall lstrlenW(const WCHAR*) { std::abort(); return 0; }
extern "C" LPWSTR __stdcall lstrcatW(LPWSTR, const WCHAR*) { std::abort(); return 0; }
DWORD __stdcall GetImeId(UINT) { std::abort(); return 0; }
UINT (__stdcall *_GetReadingString)(HIMC,UINT,LPWSTR,PINT,BOOL*,UINT*); LPINPUTCONTEXT2 (__stdcall *_ImmLockIMC)(HIMC); BOOL (__stdcall *_ImmUnlockIMC)(HIMC);
void* (__stdcall *_ImmLockIMCC)(HIMCC); BOOL (__stdcall *_ImmUnlockIMCC)(HIMCC); WCHAR g_szCandidate[10][256]; bool g_bReadingWindow; BYTE LeadByteTable[256]; UINT g_uCodePage;
int g_iReadingError; WCHAR g_szReadingString[32]; OSVERSIONINFOA g_osi;
// ---- what the function reads and calls
bool g_bHorizontalReading;
static char g_path[300], g_value[32]; static int g_opens = 0, g_queries = 0, g_closes = 0; static LONG g_openRc = 0, g_queryRc = 0; static DWORD g_mapping = 0;
extern "C" char* __stdcall lstrcpyA(char* a, const char* b) { return std::strcpy(a, b); }
extern "C" char* __stdcall lstrcatA(char* a, const char* b) { return std::strcat(a, b); }
extern "C" LONG __stdcall RegOpenKeyExA(HKEY root, const char* sub, DWORD opt, DWORD sam, HKEY* out)
{
    g_opens++; std::strcpy(g_path, sub);
    if (root != HKEY_CURRENT_USER || opt != 0 || sam != KEY_READ) return 87;
    if (g_openRc) return g_openRc; *out = (HKEY)42; return 0;
}
extern "C" LONG __stdcall RegQueryValueExA(HKEY k, const char* name, DWORD* res, DWORD* type, BYTE* data, DWORD* cb)
{
    g_queries++; std::strcpy(g_value, name);
    if (k != (HKEY)42 || res != 0 || *cb != 4) return 87;
    if (g_queryRc) return g_queryRc; *type = 4; std::memcpy(data, &g_mapping, 4); return 0;
}
extern "C" LONG __stdcall RegCloseKey(HKEY k) { if (k == (HKEY)42) g_closes++; return 0; }
"""
for q in ('0x04040404','_CHS_HKL','_CHT_HKL_NEW_CHANG_JIE'): body=body.replace('run('+q+',','run((HKL)'+q+',')
assert body.count('run((HKL)')==body.count('run(')-1
MORE="""    // every mapping 0x20..0x26 at every version, and the language part of the id
    for (unsigned v = 0x0300; v <= 0x0600; v += v == 0x0502 ? 0xfe : 1) for (unsigned m = 0x20; m <= 0x26; ++m) for (unsigned lang = 0x403; lang <= 0x405; ++lang)
        CHECK(run((HKL)0x04040404, v << 16 | lang, 0x7f00 | m) == (lang == 0x404 && (v <= 0x500 ? m == 0x22 || m == 0x23 : (v == 0x501 || v == 0x502) && m >= 0x22 && m <= 0x24)));
    CHECK(run((HKL)0xE0090405, 0x05010404, 0) == false); CHECK(run((HKL)0xE00E0805, 0x05010404, 0) == false);
"""
E='    if (g_fail) { std::printf("00cb3420_TEST FAIL'; assert body.count(E)==1; put('00cb3420',PRE+body.replace(E,MORE+E)+'\n')
# ---- the two deleting destructors: written by the compiler, reached through the call at a `delete` site
CALL="""// The function has no name in C++: a `delete` site calls it with flag 1; its address is read from that call.
typedef void* (__fastcall *TDeleting)(void* self, int, unsigned int flags);
static TDeleting Deleting()
{
    const unsigned char* p = (const unsigned char*)&DeleteSite;
    while (*p != 0xe8) ++p;                          // the one call of DeleteSite
    return (TDeleting)(p + 5 + *(const int*)(p + 1));
}
"""
def dd(a,what,inc,ty,dtor,f):
    put(a,"""// Behaviour test for %s (0x%s), on the row's own text: the destructor runs once on the object, then the object is freed when
// bit 0 of the flags is set (and only then), and the object is returned.
#include "%s"
#include <stdio.h>
#include <stdlib.h>
static int g_step, g_destroyed, g_freed, g_times; static void *g_destroyedAt, *g_freedAt, *g_watched;
%s { g_destroyed = ++g_step; g_destroyedAt = this; ++g_times; }
void __cdecl operator delete(void* p) { if (p == g_watched) { g_freed = ++g_step; g_freedAt = p; } else free(p); }
static void DeleteSite(%s* p) { delete p; }
%s#define CHECK(x) if (!(x)) { printf("%s FAIL: %%s\\n", #x); return 1; }
int main()
{
    static const unsigned int flags[8] = { 0, 1, 2, 3, 4, 5, 0xfffffffe, 0xffffffff }; TDeleting call = Deleting();
    for (int i = 0; i < 8; ++i) {
        long room[4] = { 11, 22, 33, 44 }; g_watched = room; g_step = g_destroyed = g_freed = g_times = 0; g_destroyedAt = g_freedAt = 0;
        CHECK(call(room, 0, flags[i]) == room); CHECK(g_destroyed == 1 && g_times == 1 && g_destroyedAt == room);
        CHECK(g_freed == (flags[i] & 1 ? 2 : 0) && g_freedAt == (flags[i] & 1 ? room : 0)); CHECK(room[0] == 11 && room[1] == 22 && room[2] == 33 && room[3] == 44);
    }
    printf("PASS_%s\\n"); return 0;
}
"""%(what,a.upper(),inc,dtor,ty,CALL,a,a))
dd('0040ec50',"CWideString::`scalar deleting destructor'",'../src/compiled/00/40/CLandscapeBackgroundPatch_vectordeletingdestructor_0040ec50.cpp','CWideString','CWideString::~CWideString()',0)
dd('0053e880',"std::list<long>::`scalar deleting destructor'",'../src/compiled/00/53/CLandscapeBackgroundPatch_vectordeletingdestructor_0053e880.cpp','TSelf','std::_List_base<long, std::allocator<long> >::~_List_base()',0)
