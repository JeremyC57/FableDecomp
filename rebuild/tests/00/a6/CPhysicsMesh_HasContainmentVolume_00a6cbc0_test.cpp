// Behaviour test for 0x00A6CBC0 CPhysicsMesh::HasContainmentVolume(name), linked with the row object.
#include <cstdio>
static int g_compared = 0; static bool g_ok = true;
template <class C> class CBasicString { public: int Order; bool operator<(const CBasicString& other) const; };
template <> bool CBasicString<char>::operator<(const CBasicString<char>& other) const { ++g_compared; return Order < other.Order; }   // stub: 0x00429950
class CCharString { public: CBasicString<char>* P; };
class C3DMeshVolume { public: long Word[3]; };
namespace std { template <class A, class B> struct pair { A first; B second; }; }
typedef std::pair<CCharString, C3DMeshVolume> TEntry;
static TEntry g_entry[3]; static int g_lower; static const void* g_name; static const void* g_map;
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class C> class CVectorMap { public: const std::pair<K, V>* LowerBound(const K& key) const; };
typedef CVectorMap<CCharString, C3DMeshVolume, CKeyPairCompareLess<CCharString, C3DMeshVolume> > TMap;
template <> const TEntry* TMap::LowerBound(const CCharString& key) const { g_ok &= &key == g_name && this == g_map; return g_entry + g_lower; }   // stub: 0x00A6FC40
class CPhysicsMesh { public: unsigned char Head[0x64]; const TEntry* First; const TEntry* Last; long Rest[2]; bool HasContainmentVolume(const CCharString& name) const; };   // the row

int main()
{
    static CPhysicsMesh mesh; CBasicString<char> five = { 5 }, seven = { 7 }, other = { 5 }; CCharString name = { &five };
    mesh.First = g_entry; mesh.Last = g_entry + 2; g_name = &name; g_map = &mesh.First;
    g_entry[0].first.P = &seven; g_entry[1].first.P = &other; g_entry[2].first.P = &other;
    g_lower = 2; bool ok = !mesh.HasContainmentVolume(name) && g_compared == 0;                       // the end of the map; the entry behind it is not read
    g_lower = 1; ok &= mesh.HasContainmentVolume(name) && g_compared == 1;                            // equal text in another string
    g_lower = 0; ok &= !mesh.HasContainmentVolume(name) && g_compared == 2;                           // the entry sorts after the name
    g_entry[0].first.P = &five; ok &= mesh.HasContainmentVolume(name) && g_compared == 2;             // the same data: no comparison
    g_entry[0].first.P = 0; ok &= mesh.HasContainmentVolume(name) && g_compared == 2;                 // an entry without data does not sort after the name
    name.P = 0; ok &= mesh.HasContainmentVolume(name) && g_compared == 2;                             // both without data
    g_entry[0].first.P = &seven; ok &= !mesh.HasContainmentVolume(name) && g_compared == 2;           // a name without data sorts first
    ok &= g_ok;
    std::printf(ok ? "00a6cbc0_TEST PASS\n" : "00a6cbc0_TEST FAIL\n");
    return ok ? 0 : 1;
}
