// Behaviour test for 0x00AE9F40 std::__unguarded_partition over pair<long, CCountedPointer<CParticleEmitter> > by the key, linked with the row object.
#include <cstdio>
namespace NParticleEngine { class CParticleEmitter; }
class CCPPointerInfo { public: unsigned long RefCount; void (__fastcall* DeleteFunc)(void*); void* Data; };
template <class T> class CCountedPointer { public:
    T* Data; CCPPointerInfo* Info;
    CCountedPointer() : Data(0), Info(0) { }
    CCountedPointer(const CCountedPointer& other) : Data(other.Data), Info(other.Info) { if (Info) ++Info->RefCount; }
};
template <class K, class V> class CKeyPairCompareLess { };
namespace std {
template <class A, class B> struct pair { A first; B second; };
static int g_swaps = 0;
template <class T> void __fastcall swap(T& a, T& b);
template <class I, class T, class C> I __fastcall __unguarded_partition(I first, I last, T pivot, C compare);   // the row
typedef pair<long, CCountedPointer<NParticleEngine::CParticleEmitter> > TEntry;
template <> void __fastcall swap(TEntry& a, TEntry& b)                       // stub: 0x00AE9970
{
    long k = a.first; a.first = b.first; b.first = k; CCPPointerInfo* i = a.second.Info; a.second.Info = b.second.Info; b.second.Info = i; ++g_swaps;
}
}
using std::TEntry;

int main()
{
    static const long keys[8] = { 1, 9, 3, 7, 5, 2, 8, 0 }; static TEntry e[8]; static CCPPointerInfo info[9]; int i, low = 0; bool ok = true;
    for (i = 0; i < 9; ++i) info[i].RefCount = 5;
    for (i = 0; i < 8; ++i) { e[i].first = keys[i]; e[i].second.Info = &info[keys[i] % 9]; }
    TEntry pivot; pivot.first = 5; pivot.second.Info = &info[4];
    TEntry* cut = std::__unguarded_partition(e, e + 8, pivot, CKeyPairCompareLess<long, CCountedPointer<NParticleEngine::CParticleEmitter> >());
    ok &= cut - e == 4 && std::g_swaps == 2 && info[4].RefCount == 5;         // the copy of the pivot is let go again
    for (i = 0; i < 8; ++i) { ok &= i < 4 ? e[i].first < 5 : e[i].first >= 5; ok &= e[i].second.Info == &info[e[i].first % 9]; low += e[i].first; }
    ok &= low == 35 && e[1].first == 0 && e[3].first == 2 && e[5].first == 7 && e[7].first == 9;
    std::printf(ok ? "00ae9f40_TEST PASS\n" : "00ae9f40_TEST FAIL\n");
    return ok ? 0 : 1;
}
