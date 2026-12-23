// Behaviour test for 0x0075BB00 std::vector<C3DVector>::_M_fill_insert(position, n, x): both branches inside the spare room, nothing for n == 0, x inside the vector,
// and growth when there is no room.
// Links with the row's object: the function under test is declared only.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class C3DVector { public: float X, Y, Z; };
namespace std {
struct __false_type { };
template <class _T1, class _T2> struct pair { _T1 first; _T2 second; };
template <class _Tp> class allocator;
template <class _Tp, class _Alloc = allocator<_Tp> > class vector {
public:
    _Tp* _M_start;
    _Tp* _M_finish;
    _Tp* _M_end_of_storage;
protected:
    void _M_fill_insert(_Tp* position, unsigned int n, const _Tp& x);
};
}
typedef C3DVector Element;
static void Fill(Element* p, unsigned int v) { p->X = (float)v; p->Y = (float)(v * 3); p->Z = (float)(v * 5); }
static bool Is(const Element* p, unsigned int v) { return p->X == (float)v && p->Y == (float)(v * 3) && p->Z == (float)(v * 5); }

class CTestVector : public std::vector<Element> {
public:
    void FillInsert(int pos, unsigned int n, const Element& x) { _M_fill_insert(_M_start + pos, n, x); }
};

// size elements 1, 2, 3 .. in a block with room for cap, then n copies of 99 (or of element inside) before element pos
static bool Run(int size, int cap, int pos, unsigned int n, int inside)
{
    CTestVector v;
    int i;
    v._M_start = (Element*)malloc(cap * sizeof(Element));
    v._M_finish = v._M_start + size;
    v._M_end_of_storage = v._M_start + cap;
    memset(v._M_start, 0, cap * sizeof(Element));
    for (i = 0; i < size; ++i) Fill(v._M_start + i, i + 1);
    Element* one = (Element*)calloc(1, sizeof(Element));
    Fill(one, 99);
    Element* block = v._M_start;
    v.FillInsert(pos, n, inside < 0 ? *one : v._M_start[inside]);
    const unsigned int x = inside < 0 ? 99 : inside + 1;
    if (size + (int)n > cap ? !(v._M_end_of_storage - v._M_start == 2 * size) : v._M_start != block || v._M_end_of_storage != block + cap) return false;
    if (v._M_finish - v._M_start != size + (int)n) return false;
    for (i = 0; i < v._M_finish - v._M_start; ++i)
        if (!Is(v._M_start + i, i < pos ? i + 1 : i < pos + (int)n ? x : i - (int)n + 1)) return false;
    return true;
}

int main()
{
    if (!Run(6, 12, 1, 2, -1)) { printf("FAIL two before a long tail\n"); return 1; }
    if (!Run(6, 12, 5, 4, -1)) { printf("FAIL four before a short tail\n"); return 1; }
    if (!Run(6, 12, 6, 3, -1)) { printf("FAIL three at the end\n"); return 1; }
    if (!Run(6, 12, 1, 2, 4)) { printf("FAIL an element of the vector\n"); return 1; }
    if (!Run(6, 12, 3, 0, -1)) { printf("FAIL none\n"); return 1; }
    if (!Run(4, 5, 2, 3, -1)) { printf("FAIL no room\n"); return 1; }
    printf("0075bb00_TEST PASS\n");
    return 0;
}
