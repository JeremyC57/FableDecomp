// Behaviour test for 0x009E73F0 std::vector<std::pair<CCharString, CSymbolMap::CSymbolInfo> >::_M_range_insert(pos, first, last, tag), linked with the row object: every
// size, place, range length and spare room up to 5, compared with a plain list. The stubs of CCharString note which strings are alive: a string is built only in raw
// memory, assigned and destroyed only while it lives, and at the end the strings of the vector and of the range live and no others.
#include <cstdio>
#include <cstring>
static bool g_ok = true; static int g_live = 0, g_mallocs = 0, g_frees = 0; static unsigned int g_size = 0; static void* g_freed = 0;
static unsigned long g_heap[4096]; static unsigned int g_used = 0;                    // room for the blocks of one case
static unsigned long g_start[0x40000]; static unsigned int g_started = 0;             // room for the start-up code, which calls malloc too
static unsigned char g_alive[4096]; static bool g_count = false;
extern "C" void* __cdecl malloc(unsigned int size)    // 0x00BFEA0E
{
    unsigned int words = (size + 3) / 4 + 2;
    if (!g_count) { if (g_started + words > 0x40000) return 0; g_started += words; return g_start + g_started - words; }
    if (g_used + words > 4096) return 0;
    ++g_mallocs; g_size = size; g_used += words; return g_heap + g_used - words;
}
extern "C" void __cdecl free(void* p) { if (g_count) { ++g_frees; g_freed = p; } }    // 0x00BFEA14
class CCharString { public: long Text; CCharString(const CCharString& other); ~CCharString(); const CCharString& operator=(const CCharString& other); };
static unsigned char& Alive(const CCharString* s) { long d = (const unsigned long*)s - g_heap; if (d < 0 || d >= 4096) { g_ok = false; d = 4095; } return g_alive[d]; }
CCharString::CCharString(const CCharString& other) { g_ok &= Alive(&other) == 1 && Alive(this) == 0; Text = other.Text; Alive(this) = 1; ++g_live; }
CCharString::~CCharString() { g_ok &= Alive(this) == 1; Alive(this) = 0; Text = -1; --g_live; }
const CCharString& CCharString::operator=(const CCharString& other) { g_ok &= Alive(&other) == 1 && Alive(this) == 1; Text = other.Text; return *this; }
class CSymbolMap { public: class CSymbolInfo { public: CCharString GroupName; CCharString EntryName; long Val; }; };
namespace std {
struct forward_iterator_tag { };
template <class A, class B> struct pair { A first; B second; };
template <class T> class allocator;
template <class T, class A> class vector { public: T* First; T* Last; T* End; template <class I> void _M_range_insert(I position, I first, I last, const forward_iterator_tag& tag); };   // the row
}
typedef std::pair<CCharString, CSymbolMap::CSymbolInfo> TEntry;
typedef std::vector<TEntry, std::allocator<TEntry> > TVector;
static void Put(TEntry* e, long id) { long* w = (long*)e; w[0] = id; w[1] = id + 1000; w[2] = id + 2000; w[3] = id + 3000; for (int i = 0; i < 3; ++i) Alive((CCharString*)(w + i)) = 1; g_live += 3; }
static bool Is(const TEntry* e, long id) { const long* w = (const long*)e; return w[0] == id && w[1] == id + 1000 && w[2] == id + 2000 && w[3] == id + 3000; }

static bool Run(int size, int at, int n, int spare)
{
    int i; g_live = 0; g_mallocs = g_frees = 0; g_freed = 0; g_ok = true; memset(g_alive, 0, sizeof(g_alive));
    TEntry* range = (TEntry*)g_heap; TEntry* block = range + 6; g_used = 4 * (6 + size + spare + 1);
    TVector v; v.First = block; v.Last = block + size; v.End = block + size + spare;
    for (i = 0; i < size; ++i) Put(block + i, 10 + i);
    for (i = 0; i < n; ++i) Put(range + i, 50 + i);
    g_count = true; v._M_range_insert(block + at, range, range + n, std::forward_iterator_tag()); g_count = false;
    bool ok = g_ok && v.Last - v.First == size + n && g_live == 3 * (size + n + n);
    if (n <= spare) ok = ok && v.First == block && v.End == block + size + spare && g_mallocs == 0 && g_frees == 0;             // in place
    else { int len = size + (size > n ? size : n); ok = ok && v.First != block && v.End - v.First == len && g_mallocs == 1 && g_size == (unsigned int)len * 16 && g_frees == 1 && g_freed == block; }   // a new block
    for (i = 0; ok && i < size + n; ++i) ok = Is(v.First + i, i < at ? 10 + i : i < at + n ? 50 + i - at : 10 + i - n);
    for (i = 0; ok && i < n; ++i) ok = Is(range + i, 50 + i);                                                                   // the range is only read
    return ok;
}

int main()
{
    int cases = 0, bad = 0;
    for (int size = 0; size <= 5; ++size) for (int at = 0; at <= size; ++at) for (int n = 0; n <= 5; ++n) for (int spare = 0; spare <= 5; ++spare)
        if (size + spare > 0) { ++cases; if (!Run(size, at, n, spare)) ++bad; }
    bool ok = sizeof(TEntry) == 16 && bad == 0 && cases == 750;
    std::printf(ok ? "009e73f0_TEST PASS\n" : "009e73f0_TEST FAIL\n");
    return ok ? 0 : 1;
}
