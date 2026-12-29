// Behaviour test for 0x00BEDFE0 std::__unguarded_partition over pair<long, CCompositeSurfaceInfo>; the pivot is passed by value and destroyed by the row, linked with the row object.
#include <cstdio>
class CBaseClass { public: virtual ~CBaseClass(); };
static int g_base = 0; CBaseClass::~CBaseClass() { ++g_base; }                // stub: 0x0099A2E0
class CCPPointerInfo { public: unsigned long RefCount; void (__fastcall* DeleteFunc)(void*); void* Data; };
class CCompositeSurfaceInfo { public: void* Table; void* Data; CCPPointerInfo* Info; ~CCompositeSurfaceInfo(); };
template <class K, class V> class CKeyPairCompareLess { public: };
static int g_swap = 0, g_free = 0, g_delete = 0; static void* g_freed = 0;
namespace std {
template <class A, class B> struct pair { A first; B second; };
template <class T> void __fastcall swap(T& a, T& b) { ++g_swap; long k = a.first; a.first = b.first; b.first = k; }     // stub: 0x00BED690, the keys only
template void __fastcall swap(pair<long, CCompositeSurfaceInfo>& a, pair<long, CCompositeSurfaceInfo>& b);
template <class I, class T, class C> I __fastcall __unguarded_partition(I first, I last, T pivot, C comp);                // the row
}
typedef std::pair<long, CCompositeSurfaceInfo> TPair; typedef CKeyPairCompareLess<long, CCompositeSurfaceInfo> TLess;
struct SPair { long Key; void* Table; void* Data; CCPPointerInfo* Info; }; struct SLess { char Nothing; };
typedef SPair* (__fastcall* TRow)(SPair*, SPair*, SPair, SLess);              // the same words, without a destructor on this side
void __cdecl operator delete(void* p) { ++g_free; g_freed = p; }
static void __fastcall DeleteData(void* data) { g_delete += data == (void*)0x1234; }

int main()
{
    static const long keys[10] = { 7, 2, 5, 9, 1, 5, 3, 8, 0, 6 }; SPair a[10]; int i; for (i = 0; i < 10; ++i) { SPair e = { keys[i], 0, 0, 0 }; a[i] = e; }
    TPair* (__fastcall* typed)(TPair*, TPair*, TPair, TLess) = &std::__unguarded_partition; TRow row = *(TRow*)&typed; SLess less;
    CCPPointerInfo info = { 2, &DeleteData, (void*)0x1234 }; SPair pivot = { 5, 0, 0, &info };
    SPair* cut = row(a, a + 10, pivot, less);
    static const long want[10] = { 0, 2, 3, 5, 1, 9, 5, 8, 7, 6 };
    bool ok = cut == a + 5 && g_swap == 3 && info.RefCount == 1 && g_free == 0 && g_delete == 0;
    for (i = 0; i < 10; ++i) ok &= a[i].Key == want[i];
    cut = row(a, a + 10, pivot, less);                                        // the last reference: the data and the count block go
    ok &= cut == a + 5 && g_delete == 1 && g_free == 1 && g_freed == &info && g_base == 2;
    std::printf(ok ? "00bedfe0_TEST PASS\n" : "00bedfe0_TEST FAIL\n");
    return ok ? 0 : 1;
}
