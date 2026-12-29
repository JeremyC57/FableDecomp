// Behaviour test for 0x00A6CA20 CPhysicsMesh::IsInContainmentVolume(name, position, radius), linked with the row object.
#include <cstdio>
class CCharString { public: const char* P; };
class C3DVector { public: float X, Y, Z; };
static const void* g_name; static int g_asked = 0; static bool g_ok = true; static C3DVector g_at;
class C3DMeshVolume { public: CCharString Name; long Word[2]; bool IsContainingPartOfSphere(const C3DVector& centre, float radius) const; float PeekRoughProportionOfSphereContained(const C3DVector& centre, float radius) const; };
bool C3DMeshVolume::IsContainingPartOfSphere(const C3DVector& centre, float radius) const { ++g_asked; g_ok &= &centre == &g_at && radius == 2.5f; return Word[0] == 1; }   // stubs
float C3DMeshVolume::PeekRoughProportionOfSphereContained(const C3DVector& centre, float radius) const { ++g_asked; g_ok &= &centre == &g_at && radius == 2.5f; return Word[0] * 0.25f; }
namespace std { template <class A, class B> struct pair { A first; B second; }; }
typedef std::pair<CCharString, C3DMeshVolume> TEntry;
static TEntry g_entry[6]; static int g_lower, g_upper;
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class C> class CVectorMap { public: const std::pair<K, V>* LowerBound(const K& key) const; const std::pair<K, V>* UpperBound(const K& key) const; };
typedef CVectorMap<CCharString, C3DMeshVolume, CKeyPairCompareLess<CCharString, C3DMeshVolume> > TMap;
static const void* g_map;
template <> const TEntry* TMap::LowerBound(const CCharString& key) const { g_ok &= &key == g_name && this == g_map; return g_entry + g_lower; }   // stubs: 0x00A6FC40,
template <> const TEntry* TMap::UpperBound(const CCharString& key) const { g_ok &= &key == g_name && this == g_map; return g_entry + g_upper; }   // 0x00A6FCB0
class CPhysicsMesh { public: unsigned char Head[0x64]; long Volumes[4];
    bool IsInContainmentVolume(const CCharString& name, const C3DVector& position, float radius) const;
    float PeekRoughProportionOfSphereContained(const CCharString& name, const C3DVector& position, float radius) const; };                     // the row

int main()
{
    static CPhysicsMesh mesh; CCharString name = { "x" }; g_name = &name; g_map = mesh.Volumes;
    g_entry[0].second.Word[0] = 1; g_entry[3].second.Word[0] = 1; g_entry[5].second.Word[0] = 1;
    g_lower = 1; g_upper = 5; bool ok = mesh.IsInContainmentVolume(name, g_at, 2.5f) && g_asked == 3;   // the first hit ends the walk
    g_asked = 0; g_lower = 1; g_upper = 3; ok &= !mesh.IsInContainmentVolume(name, g_at, 2.5f) && g_asked == 2;
    g_asked = 0; g_upper = 1; ok &= !mesh.IsInContainmentVolume(name, g_at, 2.5f) && g_asked == 0;
    ok &= g_ok;
    std::printf(ok ? "00a6ca20_TEST PASS\n" : "00a6ca20_TEST FAIL\n");
    return ok ? 0 : 1;
}
