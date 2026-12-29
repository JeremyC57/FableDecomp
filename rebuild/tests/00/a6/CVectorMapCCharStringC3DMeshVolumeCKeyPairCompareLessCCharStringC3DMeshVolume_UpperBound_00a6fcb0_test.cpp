// Behaviour test for 0x00A6FCB0 CVectorMap<CCharString, C3DMeshVolume>::UpperBound(key), linked with the row object: every key against sorted maps of 0 to 7
// entries, compared with a count of the entries that sort not after the key.
#include <cstdio>
#include <cstring>
struct SText { const char* Text; };                                           // CBasicString<char>
class CCharString { public: const SText* P; };
class C3DMeshVolume { public: long Word[3]; };
namespace std { template <class A, class B> struct pair { A first; B second; }; }
typedef std::pair<CCharString, C3DMeshVolume> TEntry;
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class C> class CVectorMap { public: const std::pair<K, V>* First; const std::pair<K, V>* Last; const std::pair<K, V>* End;
    const std::pair<K, V>* UpperBound(const K& key) const; };                 // the row
static bool Less(const SText* a, const SText* b) { return a != b && (!a || (b && std::strcmp(a->Text, b->Text) < 0)); }

int main()
{
    static const SText text[7] = { { "ap" }, { "apple" }, { "bear" }, { "bear" }, { "cat" }, { "dog" }, { "" } }, other[5] = { { "aardvark" }, { "bear" }, { "bearskin" }, { "cow" }, { "zebra" } };
    TEntry entry[8]; std::memset(entry, 0, sizeof entry); bool ok = sizeof(TEntry) == 16;
    for (int skip = 0; skip < 3; ++skip)                                      // the maps begin with a key without data, with "", with "ap"
        for (int count = 0; count <= 7; ++count) {
            int used = 0;
            for (int k = skip; k < 8 && used < count; ++k) entry[used++].first.P = k == 0 ? 0 : k == 1 ? &text[6] : &text[k - 2];
            CVectorMap<CCharString, C3DMeshVolume, CKeyPairCompareLess<CCharString, C3DMeshVolume> > map; map.First = entry; map.Last = entry + used; map.End = entry + 8;
            for (int q = 0; q < 13; ++q) {
                const SText* key = q < 7 ? &text[q] : q < 12 ? &other[q - 7] : 0; CCharString name = { key }; int want = 0;
                for (int i = 0; i < used; ++i) if (!Less(key, entry[i].first.P)) ++want;
                ok &= map.UpperBound(name) == entry + want;
            }
        }
    std::printf(ok ? "00a6fcb0_TEST PASS\n" : "00a6fcb0_TEST FAIL\n");
    return ok ? 0 : 1;
}
