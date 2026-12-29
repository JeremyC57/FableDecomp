// Behaviour test for 0x00AE8B50 NParticleEngine::CParticleEmitterDatabase::DeleteEmitterTemplate(handle): take the entries of one key out of the map, linked with the row object.
#include <cstdio>
class CCPPointerInfo { public: unsigned long RefCount; void (__fastcall* DeleteFunc)(void*); void* Data; };
template <class T> class CCountedPointer { public: T* Data; CCPPointerInfo* Info; };
namespace NParticleEngine { class CParticleEmitter; class CParticleEmitterDatabase { public: void DeleteEmitterTemplate(long handle); }; }   // the row
static int g_gone = 0; static long g_goneKey = 0;
namespace std {
struct __false_type { };
template <class A, class B> struct pair { A first; B second; };
typedef pair<long, CCountedPointer<NParticleEngine::CParticleEmitter> > TEntry;
template <class I> void __fastcall __destroy_aux(I first, I last, const __false_type&);
template <> void __fastcall __destroy_aux(TEntry* first, TEntry* last, const __false_type&) { for (; first != last; ++first) { ++g_gone; g_goneKey = first->first; } }   // stub: 0x00AE9D50
}
using std::TEntry; static TEntry e[8]; static CCPPointerInfo s_info[7]; static long s_database[16];             // the map stands at +0x28

static long Size() { return (TEntry*)s_database[11] - e; }
static bool Is(int i, long key, int info, unsigned long count) { return e[i].first == key && e[i].second.Info == s_info + info && s_info[info].RefCount == count; }
static void Fill()
{
    static const long key[7] = { 2, 4, 4, 4, 6, 8, 9 };
    for (int i = 0; i < 7; ++i) { s_info[i].RefCount = 10; e[i].first = key[i]; e[i].second.Data = 0; e[i].second.Info = s_info + i; }
    s_database[10] = (long)e; s_database[11] = (long)(e + 7); s_database[12] = (long)(e + 8); g_gone = 0;
}

int main()
{
    NParticleEngine::CParticleEmitterDatabase* d = (NParticleEngine::CParticleEmitterDatabase*)s_database;
    Fill(); d->DeleteEmitterTemplate(4);                                      // three go, the three behind them move down; the destructor stub leaves the counts
    bool ok = Size() == 4 && g_gone == 3 && Is(0, 2, 0, 10) && Is(1, 6, 4, 11) && Is(2, 8, 5, 11) && Is(3, 9, 6, 11) && s_info[1].RefCount == 9;
    Fill(); d->DeleteEmitterTemplate(9); ok &= Size() == 6 && g_gone == 1 && g_goneKey == 9 && Is(5, 8, 5, 10);
    Fill(); d->DeleteEmitterTemplate(5); ok &= Size() == 7 && g_gone == 0 && Is(4, 6, 4, 10) && Is(6, 9, 6, 10);   // no such key: an empty range goes
    Fill(); d->DeleteEmitterTemplate(10); ok &= Size() == 7 && g_gone == 0;   // past the end: nothing at all
    std::printf(ok ? "00ae8b50_TEST PASS\n" : "00ae8b50_TEST FAIL\n");
    return ok ? 0 : 1;
}
