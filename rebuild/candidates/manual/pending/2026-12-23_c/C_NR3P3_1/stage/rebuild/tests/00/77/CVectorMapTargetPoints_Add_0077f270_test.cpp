// Behaviour test for 0x0077F270 CVectorMap<CCharString, C3DVector, CKeyPairCompareLess<CCharString, C3DVector> >::Insert(key, value), linked with the row's
// object (the test only declares the function): a pair of the two copies goes to the end of the vector and is destroyed again; the byte at +0xd becomes true.
#include <stdio.h>
#include <string.h>
static char g_log[128]; static void Log(const char* f, long a) { char t[32]; sprintf(t, f, a); if (strlen(g_log) + strlen(t) < sizeof(g_log)) strcat(g_log, t); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s log %s\n", __LINE__, #c, g_log); return 1; } } while (0)
class CCharString { public: long Data; explicit CCharString(long d) : Data(d) { } CCharString(const CCharString& o); ~CCharString(); };
CCharString::CCharString(const CCharString& o) : Data(o.Data + 100) { Log("c%ld ", o.Data); }                    // marks the copy; 0x0099EC30
CCharString::~CCharString() { Log("~%ld ", Data); }                                                              // 0x0099EAE0
class C3DVector { public: float X, Y, Z; };
namespace std { template <class A, class B> struct pair { A first; B second; }; template <class T> class allocator { }; template <class T, class A> class vector { public: T* First; T* Last; T* End; void push_back(const T&); }; }
template <class K, class V> class CKeyPairCompareLess { };
template <class K, class V, class C> class CVectorMap { public: std::vector<std::pair<K, V>, std::allocator<std::pair<K, V> > > Vector; C Compare; bool Dirty; unsigned char Pad[2]; void Insert(const K& key, const V& value); };
typedef std::pair<CCharString, C3DVector> Pair; typedef CVectorMap<CCharString, C3DVector, CKeyPairCompareLess<CCharString, C3DVector> > Map;
static union { double Align; unsigned char Raw[sizeof(Map)]; } g_map; static long g_key; static C3DVector g_value;
template <> void std::vector<Pair, std::allocator<Pair> >::push_back(const Pair& p) { Log((void*)this == g_map.Raw ? "p%ld " : "!p%ld ", p.first.Data); g_key = p.first.Data; g_value = p.second; }
int main()
{
    CHECK(sizeof(Map) == 0x10 && sizeof(Pair) == 0x10);
    for (int dirty = 0; dirty < 2; ++dirty) {
        unsigned char want[0x10]; memset(g_map.Raw, 0x5A, sizeof(g_map)); memset(want, 0x5A, sizeof(want)); g_map.Raw[0xd] = (unsigned char)dirty; want[0xd] = 1;
        union { long Data; unsigned char Raw[4]; } key; key.Data = 7 + dirty; C3DVector at = { 1.5f + dirty, -2.0f, 3.25f }; g_log[0] = 0;
        ((Map*)g_map.Raw)->Insert(*(const CCharString*)&key, at);
        CHECK(strcmp(g_log, dirty ? "c8 p108 ~108 " : "c7 p107 ~107 ") == 0 && g_key == 107 + dirty && memcmp(&g_value, &at, sizeof(at)) == 0);
        CHECK(memcmp(want, g_map.Raw, sizeof(want)) == 0);
    }
    printf("0077f270_TEST PASS\n");
    return 0;
}
