// Behaviour test for 0x006B7290 CArray<NEnvironmentInternal::CEnvironmentThemePriorityStack>::push_back(x): a copy at the end, inside the spare room and through growth.
// Links with the row's object, which holds the element's copy constructor and destructor too: the test only declares push_back. Every stack has entries with weights, so a copy
// must have storage of its own at both levels. Freed blocks are noted by the test's own free and stay readable; growth must free each old block exactly once.
#include <stdio.h>
#include <string.h>

namespace NEnvironmentInternal {
struct Weight { long Id; float Value; bool Lock; };
struct Entry { float Base; bool Locked; Weight* Start; Weight* Finish; Weight* End; long Target; float Initial; bool Active; double Time; float Duration; };
class CEnvironmentThemePriorityStack { public: Entry* Start; Entry* Finish; Entry* End; };      // CArray<CEnvironmentThemePriorityStackEntry>
}
namespace std {
template <class _Tp> class allocator;
template <class _Tp, class _Alloc = allocator<_Tp> > class vector { public: _Tp* _M_start; _Tp* _M_finish; _Tp* _M_end_of_storage; };
}
template <class T> class CArray : public std::vector<T> { public: void push_back(const T& x); };
typedef NEnvironmentInternal::CEnvironmentThemePriorityStack Element;
using NEnvironmentInternal::Entry;
using NEnvironmentInternal::Weight;

static const void* g_freed[64];
static int g_frees = 0;
extern "C" void __cdecl free(void* p) { if (p != 0 && g_frees < 64) g_freed[g_frees++] = p; }
static int Freed(const void* p) { int n = 0; for (int i = 0; i < g_frees; ++i) if (g_freed[i] == p) ++n; return n; }

static Weight g_weights[8][3];
static Entry g_entries[8][2];
static void Fill(Element* p, int v)          // a stack of two entries with 1 and 3 weights
{
    memset(g_entries[v], 0, sizeof g_entries[v]); memset(g_weights[v], 0, sizeof g_weights[v]);
    for (int e = 0; e < 2; ++e) {
        Entry& t = g_entries[v][e];
        t.Base = v + e * 0.5f; t.Locked = e != 0; t.Target = v * 10 + e; t.Initial = 0.25f * v; t.Active = e == 0; t.Time = v * 100.0 + e; t.Duration = 2.0f + v;
        t.Start = e ? g_weights[v + 1] : g_weights[v]; t.Finish = t.End = t.Start + (e ? 3 : 1);
    }
    for (int w = 0; w < 3; ++w) { g_weights[v + 1][w].Id = v * 7 + w; g_weights[v + 1][w].Value = w + 0.5f; g_weights[v + 1][w].Lock = w == 1; }
    g_weights[v][0].Id = v * 3; g_weights[v][0].Value = 9.0f; g_weights[v][0].Lock = true;
    p->Start = g_entries[v]; p->Finish = p->End = p->Start + 2;
}
static bool Same(const Element& a, const Element& b)      // equal contents, no storage in common
{
    if (a.Start == b.Start || a.Finish - a.Start != b.Finish - b.Start) return false;
    for (int e = 0; e < b.Finish - b.Start; ++e) {
        const Entry& x = a.Start[e]; const Entry& y = b.Start[e];
        if (x.Base != y.Base || x.Locked != y.Locked || x.Target != y.Target || x.Initial != y.Initial || x.Active != y.Active || x.Time != y.Time || x.Duration != y.Duration) return false;
        if (x.Start == y.Start || x.Finish - x.Start != y.Finish - y.Start) return false;
        for (int w = 0; w < y.Finish - y.Start; ++w) if (x.Start[w].Id != y.Start[w].Id || x.Start[w].Value != y.Start[w].Value || x.Start[w].Lock != y.Start[w].Lock) return false;
    }
    return true;
}
static int Fail(const char* what) { printf("006b7290_TEST FAIL %s\n", what); return 1; }

int main()
{
    if (sizeof(Entry) != 48 || sizeof(Element) != 12) return Fail("size");
    static Element block[2];
    static Element one[3];
    static CArray<Element> v;
    Fill(&one[0], 0); Fill(&one[1], 2); Fill(&one[2], 4);
    v._M_start = v._M_finish = block; v._M_end_of_storage = block + 2;
    g_frees = 0;
    v.push_back(one[0]);
    v.push_back(one[1]);
    int frees = g_frees;
    if (v._M_start != block || v._M_finish != block + 2 || v._M_end_of_storage != block + 2 || frees != 0) return Fail("spare room");
    if (!Same(block[0], one[0]) || !Same(block[1], one[1])) return Fail("copy");
    const void* old[7] = { block, 0, 0, 0, 0, 0, 0 };
    for (int s = 0; s < 2; ++s) { old[1 + s * 3] = block[s].Start; old[2 + s * 3] = block[s].Start[0].Start; old[3 + s * 3] = block[s].Start[1].Start; }
    v.push_back(one[2]);
    frees = g_frees;
    if (v._M_start == block || v._M_finish - v._M_start != 3 || v._M_end_of_storage - v._M_start != 4) return Fail("growth");
    for (int i = 0; i < 3; ++i) if (!Same(v._M_start[i], one[i])) return Fail("element");
    if (frees != 7) return Fail("number of blocks freed");
    for (int k = 0; k < 7; ++k) if (Freed(old[k]) != 1) return Fail("freed exactly once");
    printf("006b7290_TEST PASS\n");
    return 0;
}
