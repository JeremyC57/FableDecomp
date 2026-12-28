// Behaviour test for 0x006A1230, CTCCarrying::IsCarrySlotFree. It links the row's object.
// Tables of 0 to 4 slots with each of them empty in turn, asked for the numbers -4 to 8: true only for a slot of the table without a thing; a number that is not in the table is not free.
// GetPItem 0x00A01B50 is the test's own.
#include <cstdio>

class CBaseObject;
class CThing { public: long Unused; };
class CBaseIntelligentPointer { public: void* Table; CThing* Item; CBaseObject* GetPItem() const; };
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)Item; }
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer { };
namespace std { template <class A, class B> struct pair { A first; B second; }; }
template <class K, class V> class CKeyPairCompareLess { public: bool Unused; };
template <class K, class V, class C> class CVectorMap { public: const std::pair<K, V>* LowerBound(const K& key) const; std::pair<K, V> *First, *Last, *End; };
typedef CIntelligentPointer<CThing> Pointer;
typedef std::pair<long, Pointer> Entry;
typedef CVectorMap<long, Pointer, CKeyPairCompareLess<long, Pointer> > Map;
class CTCCarrying { public:
    void* Table; char Base[8]; Map CarrySlots; char Rest[8];
    bool HasCarrySlot(long slot) const; CThing* GetThingInCarrySlot(long slot) const; bool IsCarrySlotFree(long slot) const;
};
#define CHECK(x) if (!(x)) { std::printf("006a1230_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    static CThing thing[4]; static Entry e[7]; static CTCCarrying c;
    static const long slot[6] = { -2, 0, 1, 5, 3, 7 };       // the last two stand behind the end of the shorter tables
    for (int n = 0; n <= 4; ++n) for (int empty = -1; empty < n; ++empty) {
        for (int i = 0; i < 6; ++i) { e[i].first = slot[i]; e[i].second.Item = i == empty || i > 3 ? 0 : &thing[i]; }
        c.CarrySlots.First = e; c.CarrySlots.Last = e + n; c.CarrySlots.End = e + 6;
        for (long s = -4; s <= 8; ++s) {
            int at = -1; for (int i = 0; i < n; ++i) if (slot[i] == s) at = i;
            CHECK(c.IsCarrySlotFree(s) == (at >= 0 && at == empty))
        }
    }
    std::printf("006a1230_TEST PASS\n");
    return 0;
}
