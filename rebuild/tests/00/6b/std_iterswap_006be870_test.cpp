// Behaviour test for 0x006BE870, std::swap of two registered pieces of music (a number and a CMusicManager::CRegisteredMusicEntry). It links the row's object.
// Every field changes places, the strings through the functions of CWideString; no string is left over.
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

#pragma comment(linker, "/alternatename:@Swap@8=??$swap@U?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@@std@@YIXAAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@0@0@Z")
extern "C" void __fastcall Swap(Entry& a, Entry& b);
#define CHECK(x) if (!(x)) { std::printf("006be870_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    if (sizeof(Entry) != 24) return 3;
    { Entry a(0), b(1);
    for (int i = 0; i < 8; ++i) for (int j = 0; j < 8; ++j) {
        a.Set(10 + i, i); b.Set(-20 - j, j);
        Swap(a, b);
        CHECK(a.Is(-20 - j, j) && b.Is(10 + i, i) && g_live == 4)
        for (int k = 0; k < 16; ++k) CHECK(g_users[k] == (k / 2 == i) + (k / 2 == j))
        Swap(b, b);
        CHECK(b.Is(10 + i, i) && g_live == 4)
    } }
    CHECK(g_live == 0)
    std::printf("006be870_TEST PASS\n");
    return 0;
}
