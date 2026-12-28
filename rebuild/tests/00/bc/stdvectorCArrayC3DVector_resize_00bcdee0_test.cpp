// Behaviour test for 0x00BCDEE0, std::vector<CArray<C3DVector> >::resize(n). It links the row's object.
// Behind the old end the vector gets empty arrays; what is cut off gives its block back; when the space does not do, the arrays move to a new block with their contents.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Resize@12=?resize@?$vector@V?$CArray@VC3DVector@@@@V?$allocator@V?$CArray@VC3DVector@@@@@std@@@std@@QAEXI@Z")
#pragma comment(linker, "/alternatename:??4?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@QAEAAV01@ABV01@@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
void operator delete(void*) { Unexpected(); }
struct Points { float *First, *Last, *End; };
struct Rows { Points *First, *Last, *End; };
extern "C" void __fastcall Resize(Rows* rows, int, unsigned n);

static void* g_freed[64];
static int g_frees, g_bad;
extern "C" void __cdecl free(void* p) { if (p && g_frees < 64) g_freed[g_frees++] = p; }                                          // notes every block and gives nothing back
static int Freed(const void* p) { int n = 0; for (int i = 0; i < g_frees; ++i) n += g_freed[i] == p; return n; }
class C3DVector; template<class T> class CArray;
namespace std {   // std::fill for these arrays, 0x00BCD8F0: the new arrays stand behind the old end, so there is nothing to fill
template<class I, class V> void __fastcall fill(I first, I last, const V& x);
template<> void __fastcall fill(CArray<C3DVector>* first, CArray<C3DVector>* last, const CArray<C3DVector>& x) { const Points& p = (const Points&)x; if (first != last || p.First || p.Last) g_bad = 1; }
}

static bool Run(unsigned size, unsigned space, unsigned n)
{
    Rows rows = { 0, 0, 0 }; Points old[8]; g_frees = g_bad = 0;
    if (space) rows.First = new Points[space];
    rows.Last = rows.First + size; rows.End = rows.First + space;
    for (unsigned i = 0; i < size; ++i) {
        Points p = { 0, 0, 0 };
        if (i != 1) { p.First = new float[6]; p.Last = p.First + 3; p.End = p.First + 6; p.First[0] = (float)i; p.First[1] = i + 0.25f; p.First[2] = i + 0.5f; }   // one array is empty
        rows.First[i] = old[i] = p;
    }
    Points* before = rows.First;
    Resize(&rows, 0, n);
    const bool moved = n > space;
    const unsigned grown = moved ? size + (n - size > size ? n - size : size) : space;
    if (g_bad || rows.Last != rows.First + n || rows.End != rows.First + grown || (!moved && rows.First != before)) return false;
    if (before && Freed(before) != (moved ? 1 : 0)) return false;                                                                 // the old block goes once, and only when the arrays moved
    if (moved && (rows.First == before || Freed(rows.First))) return false;
    int gone = moved && before ? 1 : 0;
    for (unsigned i = 0; i < size; ++i) if (old[i].First) {
        const bool stays = !moved && i < n;                                                                                       // a moved array is copied, and the old one goes
        if (Freed(old[i].First) != (stays ? 0 : 1) || (stays && rows.First[i].First != old[i].First)) return false;
        gone += !stays;
    }
    if (g_frees != gone) return false;
    for (unsigned i = 0; i < n; ++i) {
        const Points& p = rows.First[i];
        if (i >= size || i == 1) { if (p.First != p.Last || p.First != p.End) return false; continue; }
        if (Freed(p.First) || p.Last != p.First + 3 || p.First[0] != i || p.First[1] != i + 0.25f || p.First[2] != i + 0.5f) return false;
        for (unsigned j = 0; j < i; ++j) if (rows.First[j].First == p.First) return false;
    }
    return true;
}

int main()
{
    static const unsigned cases[][3] = { { 0, 0, 0 }, { 0, 0, 1 }, { 0, 0, 2 }, { 0, 4, 2 }, { 2, 4, 4 }, { 2, 2, 3 }, { 3, 3, 8 }, { 4, 6, 4 }, { 4, 6, 1 }, { 4, 4, 0 }, { 3, 5, 2 } };
    for (int i = 0; i < 11; ++i)
        if (!Run(cases[i][0], cases[i][1], cases[i][2])) { std::printf("00bcdee0_TEST FAIL case %d\n", i); return 1; }
    std::printf("00bcdee0_TEST PASS\n");
    return 0;
}
