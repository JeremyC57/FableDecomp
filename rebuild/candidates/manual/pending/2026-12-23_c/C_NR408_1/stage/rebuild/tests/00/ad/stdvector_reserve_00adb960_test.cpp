// Behaviour test for 0x00ADB960 std::vector<CVertexGroupBlockOptimiser::CBlockInfo>::reserve, linked with the row object: only when the capacity is
// smaller than n the block is replaced by one of n records that holds copies of the old ones, and the old block is freed; an empty vector only gets its block;
// the size stays. `malloc` and `free` are recorders here (malloc hands out the rooms below in turn).
#include <cstdio>

static long g_room[4][64]; static int g_mallocs = 0, g_frees = 0; static unsigned int g_asked = 0; static void* g_freed = 0;
static bool g_on = false;                                           // the run-time library asks too, before and after: it gets its own room
static long g_library[16384]; static unsigned int g_used = 0;
static void* Library(unsigned int size) { void* p = &g_library[g_used]; g_used += (size + 15) / 16 * 4; return g_used <= 16384 ? p : 0; }
extern "C" void* __cdecl malloc(unsigned int size) { if (!g_on) return Library(size); g_asked = size; return g_mallocs < 4 ? g_room[g_mallocs++] : 0; }
extern "C" void __cdecl free(void* p) { if (!g_on) return; ++g_frees; g_freed = p; }

class CVertexGroupBlockOptimiser { public: class CBlockInfo { public: long Word0, Word1, Word2; }; };      // 12 bytes, plain data
typedef CVertexGroupBlockOptimiser::CBlockInfo Block;
namespace std {
template <class T> class allocator;
template <class T, class A> class vector { public: T* _M_start; T* _M_finish; T* _M_end; void reserve(unsigned int n); };      // the row
}
typedef std::vector<Block, std::allocator<Block> > Vector;

static bool Is(const Vector& v, void* block, int size, int capacity) { return v._M_start == block && v._M_finish == v._M_start + size && v._M_end == v._M_start + capacity; }

static bool Run()
{
    Vector v; v._M_start = v._M_finish = v._M_end = 0;
    g_mallocs = g_frees = 0;
    v.reserve(0);                                                   // 0 is not smaller than 0
    if (!Is(v, 0, 0, 0) || g_mallocs || g_frees) return false;
    v.reserve(3);                                                   // empty: a block, nothing to copy, nothing to free
    if (!Is(v, g_room[0], 0, 3) || g_mallocs != 1 || g_asked != 36 || g_frees) return false;
    for (long i = 0; i < 2; ++i) { v._M_finish->Word0 = 10 + i; v._M_finish->Word1 = 20 + i; v._M_finish->Word2 = 30 + i; ++v._M_finish; }
    v.reserve(3); v.reserve(1);                                     // room enough
    if (!Is(v, g_room[0], 2, 3) || g_mallocs != 1 || g_frees) return false;
    for (int i = 0; i < 64; ++i) g_room[1][i] = -1;
    v.reserve(5);                                                   // grows
    if (!Is(v, g_room[1], 2, 5) || g_mallocs != 2 || g_asked != 60 || g_frees != 1 || g_freed != g_room[0]) return false;
    for (long i = 0; i < 2; ++i) if (v._M_start[i].Word0 != 10 + i || v._M_start[i].Word1 != 20 + i || v._M_start[i].Word2 != 30 + i) return false;
    return g_room[1][6] == -1;                                      // not a word more than the two records
}

int main()
{
    g_on = true;
    bool ok = Run();
    g_on = false;
    printf(ok ? "00adb960_TEST PASS\n" : "00adb960_TEST FAIL\n");
    return ok ? 0 : 1;
}
