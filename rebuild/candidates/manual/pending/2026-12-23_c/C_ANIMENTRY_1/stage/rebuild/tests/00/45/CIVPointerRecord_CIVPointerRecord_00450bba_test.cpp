// Behaviour test for 0x00450BBA, CAnimationEntry::~CAnimationEntry(). It links the row's object.
// The entry's component map gives back one count and is deleted at zero (virtual slot 1); the entry's pointer is null afterwards. The three words stay.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Destroy@4=??1CAnimationEntry@@QAE@XZ")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
void operator delete(void*) { Unexpected(); }
struct Components { void** Table; long Count; int Deleted; };
struct Entry { long BankIndex, AnimName, GroupName; Components* Parts; };
extern "C" void __fastcall Destroy(Entry* entry);

static int g_bad;
static void __fastcall NotCalled(Components*) { g_bad = 1; }
static void __fastcall Delete(Components* parts) { if (parts->Count != 0) g_bad = 1; ++parts->Deleted; }
static void* g_parts[] = { (void*)&NotCalled, (void*)&Delete };

// count: the map's count before; -1 = no map
static bool Run(long count)
{
    Components a = { g_parts, count, 0 };
    Entry e[3];
    std::memset(e, 0xCD, sizeof e);
    Entry entry = { 1, 2, 3, count < 0 ? 0 : &a }, after = { 1, 2, 3, 0 };
    e[1] = entry;
    Destroy(&e[1]);
    if (g_bad || std::memcmp(&e[1], &after, sizeof after)) return false;
    if (a.Count != (count < 0 ? count : count - 1) || a.Deleted != (count == 1 ? 1 : 0)) return false;
    for (unsigned i = 0; i < sizeof e[0]; ++i) if (((unsigned char*)&e[0])[i] != 0xCD || ((unsigned char*)&e[2])[i] != 0xCD) return false;
    return true;
}

int main()
{
    static const long counts[] = { 1, 2, 7, -1 };
    for (int i = 0; i < 4; ++i)
        if (!Run(counts[i])) { std::printf("00450bba_TEST FAIL count %ld\n", counts[i]); return 1; }
    std::printf("00450bba_TEST PASS\n");
    return 0;
}
