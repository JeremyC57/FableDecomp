// Behaviour test for 0x006A3440, std::__unguarded_partition of pairs of a number and a CIntelligentPointer<CThing>. It links the row's object.
// All arrangements of five keys, with each of them as the pivot: the order of the result and the place that is returned are those of the algorithm of STLport, no object is lost, and the pivot is destroyed.
#include <cstdio>
#include <cstring>

class CBaseObject { };
class CBaseIntelligentPointer { public:                      // the engine's four functions; here a pointer counts itself at its object
    CBaseIntelligentPointer();
    virtual ~CBaseIntelligentPointer();
    CBaseObject* GetPItem() const;
    void SetPItem(CBaseObject* item);
    CBaseObject* Item;
};
static CBaseObject g_object[8]; static int g_users[8], g_live;
static void Count(CBaseObject* o, int by) { if (o) g_users[o - g_object] += by; }
CBaseIntelligentPointer::CBaseIntelligentPointer() : Item(0) { ++g_live; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Count(Item, -1); Item = 0; --g_live; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return Item; }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { Count(item, 1); Count(Item, -1); Item = item; }

struct Entry { long Key; CBaseIntelligentPointer Pointer; Entry() { } Entry(const Entry& o) : Key(o.Key) { Pointer.SetPItem(o.Pointer.Item); } private: Entry& operator=(const Entry&); };
struct Less { long Unused; };
#pragma comment(linker, "/alternatename:@Partition@24=??$__unguarded_partition@PAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@std@@U12@V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@@std@@YIPAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@0@PAU10@0U10@V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@@Z")
extern "C" Entry* __fastcall Partition(Entry* first, Entry* last, Entry pivot, Less less);
#define CHECK(x) if (!(x)) { std::printf("006a3440_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    { Entry e[7]; Less less = { 0 };
    for (int code = 0; code < 1024; ++code) for (int p = 1; p <= 5; ++p) {
        long key[7]; int object[7]; int i;
        key[0] = -9; key[6] = 9; object[0] = -1; object[6] = 6;
        for (i = 1; i <= 5; ++i) { key[i] = (code >> (2 * i - 2) & 3) - 1; object[i] = i; }
        for (i = 0; i < 7; ++i) { e[i].Key = key[i]; e[i].Pointer.SetPItem(object[i] < 0 ? 0 : &g_object[object[i]]); }
        long pivot = key[p]; int first = 1, last = 6;
        for (;;) {
            while (key[first] < pivot) ++first;
            --last; while (pivot < key[last]) --last;
            if (!(first < last)) break;
            long k = key[first]; key[first] = key[last]; key[last] = k; int o = object[first]; object[first] = object[last]; object[last] = o; ++first;
        }
        CHECK(Partition(e + 1, e + 6, e[p], less) == e + first)
        for (i = 0; i < 7; ++i) CHECK(e[i].Key == key[i] && e[i].Pointer.Item == (object[i] < 0 ? 0 : &g_object[object[i]]))
        for (i = 1; i < 7; ++i) CHECK(g_users[i] == 1)
        CHECK(g_live == 7)
    } }
    CHECK(g_live == 0)
    std::printf("006a3440_TEST PASS\n");
    return 0;
}
