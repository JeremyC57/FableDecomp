// Behaviour test for 0x00A6CA80 CPhysicsMesh::PeekRoughProportionOfSphereContained(name, position, radius), linked with the row object.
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

static float Ask(const CPhysicsMesh& mesh, const CCharString& name, int lower, int upper) { g_asked = 0; g_lower = lower; g_upper = upper; return mesh.PeekRoughProportionOfSphereContained(name, g_at, 2.5f); }

int main()
{
    static CPhysicsMesh mesh; CCharString name = { "x" }; g_name = &name; g_map = mesh.Volumes;
    static const long quarter[6] = { 1, 2, 3, -4, -2, 1 }; for (int i = 0; i < 6; ++i) g_entry[i].second.Word[0] = quarter[i];
    bool ok = Ask(mesh, name, 0, 2) == 0.75f && g_asked == 2;
    ok &= Ask(mesh, name, 0, 3) == 1.0f && g_asked == 3;                      // held at one
    ok &= Ask(mesh, name, 2, 5) == 0.0f && g_asked == 3;                      // and at zero
    ok &= Ask(mesh, name, 2, 4) == 0.0f && g_asked == 2 && Ask(mesh, name, 1, 4) == 0.25f && Ask(mesh, name, 3, 3) == 0.0f && g_asked == 0 && g_ok;
    std::printf(ok ? "00a6ca80_TEST PASS\n" : "00a6ca80_TEST FAIL\n");
    return ok ? 0 : 1;
}
