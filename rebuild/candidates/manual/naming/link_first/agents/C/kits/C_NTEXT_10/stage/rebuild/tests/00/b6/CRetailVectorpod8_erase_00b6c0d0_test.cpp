// Behaviour test for 0x00B6C0D0 std::vector<CEngineLandscapeRenderer::CSubPatchSorterEntry>::erase(first, last), linked with the row object.
#include <cstdio>
class CEngineLandscapeRenderer { public: struct CSubPatchSorterEntry { void* Patch; long Bits; }; };
typedef CEngineLandscapeRenderer::CSubPatchSorterEntry TEntry;
namespace std {
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector { public: T* Start; T* Finish; T* EndOfStorage; T* erase(T* first, T* last); };   // the row
}

int main()
{
    static TEntry e[8]; int i; for (i = 0; i < 8; ++i) { e[i].Patch = e + i; e[i].Bits = i; }
    std::vector<TEntry> v = { e, e + 7, e + 8 };
    bool ok = v.erase(e + 1, e + 3) == e + 1 && v.Finish == e + 5 && v.Start == e && v.EndOfStorage == e + 8;
    static const int want[8] = { 0, 3, 4, 5, 6, 5, 6, 7 };                   // the words behind the new end stay
    for (i = 0; i < 8; ++i) ok &= e[i].Patch == e + want[i] && e[i].Bits == want[i];
    ok &= v.erase(e + 2, e + 5) == e + 2 && v.Finish == e + 2;               // up to the end: nothing moves
    ok &= v.erase(e, e) == e && v.Finish == e + 2 && e[0].Bits == 0 && e[1].Bits == 3;
    std::printf(ok ? "00b6c0d0_TEST PASS\n" : "00b6c0d0_TEST FAIL\n");
    return ok ? 0 : 1;
}
