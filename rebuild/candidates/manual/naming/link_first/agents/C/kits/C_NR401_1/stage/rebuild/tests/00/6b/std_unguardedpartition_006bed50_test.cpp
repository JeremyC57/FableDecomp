// Behaviour test for 0x006BED50, std::__unguarded_partition of registered pieces of music (a number and a CMusicManager::CRegisteredMusicEntry). It links the row's object.
// All arrangements of five keys, with each of them as the pivot: the order of the result and the place that is returned are those of the algorithm of STLport, every field moves with its key, and no string is left over.
#include <cstdio>
#include <cstring>

static int g_users[16], g_live;
class CWideString { public:                                  // the engine's three functions; here a string is a number with a count
    int Text;
    CWideString(int text) : Text(text) { ++g_users[Text]; ++g_live; }
    CWideString(const CWideString& other);
    ~CWideString();
    const CWideString& operator=(const CWideString& other);
};
CWideString::CWideString(const CWideString& other) : Text(other.Text) { ++g_users[Text]; ++g_live; }
CWideString::~CWideString() { --g_users[Text]; --g_live; }
const CWideString& CWideString::operator=(const CWideString& other) { ++g_users[other.Text]; --g_users[Text]; Text = other.Text; return *this; }
struct Entry {                                               // key, source file, destination file, gain, offset, cached
    long Key; CWideString Source, Destination; float Gain, Offset; bool Cached;
    Entry(int i) : Key(0), Source(2 * i), Destination(2 * i + 1), Gain(0), Offset(0), Cached(false) { }
    Entry(const Entry& o) : Key(o.Key), Source(o.Source), Destination(o.Destination), Gain(o.Gain), Offset(o.Offset), Cached(o.Cached) { }
    void Set(long key, int i) { Key = key; Source = CWideString(2 * i); Destination = CWideString(2 * i + 1); Gain = i * 0.5f; Offset = -1.0f - i; Cached = i % 2 == 1; }
    bool Is(long key, int i) const { return Key == key && Source.Text == 2 * i && Destination.Text == 2 * i + 1 && Gain == i * 0.5f && Offset == -1.0f - i && Cached == (i % 2 == 1); }
private: Entry& operator=(const Entry&);
};

struct Less { long Unused; };
#pragma comment(linker, "/alternatename:@Partition@36=??$__unguarded_partition@PAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@U12@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@std@@YIPAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@0@PAU10@0U10@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@Z")
extern "C" Entry* __fastcall Partition(Entry* first, Entry* last, Entry pivot, Less less);
#define CHECK(x) if (!(x)) { std::printf("006bed50_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    if (sizeof(Entry) != 24) return 3;
    { Entry e0(0), e1(1), e2(2), e3(3), e4(4), e5(5), e6(6);
      Entry e[7] = { e0, e1, e2, e3, e4, e5, e6 }; Less less = { 0 };
    for (int code = 0; code < 1024; ++code) for (int p = 1; p <= 5; ++p) {
        long key[7]; int object[7]; int i;
        key[0] = -9; key[6] = 9;
        for (i = 0; i < 7; ++i) object[i] = i;
        for (i = 1; i <= 5; ++i) key[i] = (code >> (2 * i - 2) & 3) - 1;
        for (i = 0; i < 7; ++i) e[i].Set(key[i], i);
        long pivot = key[p]; int first = 1, last = 6;
        for (;;) {
            while (key[first] < pivot) ++first;
            --last; while (pivot < key[last]) --last;
            if (!(first < last)) break;
            long k = key[first]; key[first] = key[last]; key[last] = k; int o = object[first]; object[first] = object[last]; object[last] = o; ++first;
        }
        CHECK(Partition(e + 1, e + 6, e[p], less) == e + first)
        for (i = 0; i < 7; ++i) CHECK(e[i].Is(key[i], object[i]))
        for (i = 0; i < 14; ++i) CHECK(g_users[i] == 2)
        CHECK(g_live == 28)
    } }
    CHECK(g_live == 0)
    std::printf("006bed50_TEST PASS\n");
    return 0;
}
