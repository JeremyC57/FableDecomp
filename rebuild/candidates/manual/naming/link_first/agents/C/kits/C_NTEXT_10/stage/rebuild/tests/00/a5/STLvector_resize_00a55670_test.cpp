// Behaviour test for 0x00A55670 vector<C3DAnimationSequenceData::C3DVectorWord>::resize(n, x): the tail goes, or copies of x are asked for at the end, linked with the row object.
#include <cstdio>
class C3DAnimationSequenceData { public: class C3DVectorWord { public: short X, Y, Z; }; };
typedef C3DAnimationSequenceData::C3DVectorWord TElem;
namespace std {
template <class T> class allocator;
template <class T, class A> class vector { public:
    T* Start; T* Finish; T* End;
    void resize(unsigned int n, const T& x);                                  // the row
    void _M_fill_insert(T* pos, unsigned int n, const T& x);
};
}
typedef std::vector<TElem, std::allocator<TElem> > TVec;
static int g_fill = 0; static TElem* g_pos; static unsigned int g_n; static const TElem* g_x;
template <class T, class A> void std::vector<T, A>::_M_fill_insert(T* pos, unsigned int n, const T& x) { ++g_fill; g_pos = pos; g_n = n; g_x = &x; }   // stub: 0x00A552B0
template void std::vector<TElem, std::allocator<TElem> >::_M_fill_insert(TElem*, unsigned int, const TElem&);

int main()
{
    TElem a[8]; for (int i = 0; i < 8; ++i) { a[i].X = (short)i; a[i].Y = (short)(10 + i); a[i].Z = (short)(20 + i); }
    TElem x = { 7, 8, 9 }; TVec v; v.Start = a; v.Finish = a + 6; v.End = a + 8;
    v.resize(4, x); bool ok = v.Start == a && v.Finish == a + 4 && v.End == a + 8 && g_fill == 0;
    ok &= a[3].X == 3 && a[3].Z == 23 && a[4].X == 4 && a[5].Y == 15;          // nothing behind the end: no element moves
    v.resize(7, x); ok &= g_fill == 1 && g_pos == a + 4 && g_n == 3 && g_x == &x && v.Finish == a + 4;
    v.resize(4, x); ok &= g_fill == 2 && g_pos == a + 4 && g_n == 0;           // the same size: an insertion of none
    v.resize(0, x); ok &= g_fill == 2 && v.Finish == a;
    std::printf(ok ? "00a55670_TEST PASS\n" : "00a55670_TEST FAIL\n");
    return ok ? 0 : 1;
}
