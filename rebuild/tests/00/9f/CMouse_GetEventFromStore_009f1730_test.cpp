// Behaviour test for 0x009F1730 CGameEventPackageSet::GetPackage(unsigned long) const: the package with this index, linked with the row object.
#include <cstdio>
class CGameEventPackage;
class CGameEventPackageSet { public: const CGameEventPackage* GetPackage(unsigned long index) const; };   // the row

int main()
{
    static char set[4]; const CGameEventPackageSet* s = (const CGameEventPackageSet*)set;   // a count, then packages of 0x648 bytes
    bool ok = (const char*)s->GetPackage(0) == set + 4 && (const char*)s->GetPackage(1) == set + 4 + 0x648 && (const char*)s->GetPackage(49) == set + 4 + 49 * 0x648;
    std::printf(ok ? "009f1730_TEST PASS\n" : "009f1730_TEST FAIL\n");
    return ok ? 0 : 1;
}
