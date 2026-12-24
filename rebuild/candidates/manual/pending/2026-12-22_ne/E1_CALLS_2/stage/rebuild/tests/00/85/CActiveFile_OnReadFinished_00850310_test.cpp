#include <cstdio>

struct CActiveFile { void* m_buf; };
namespace std { template <class T1, class T2> struct pair; template <class T1, class T2> class list; template <class T1> class allocator;
    template <class T1, class T2> class _List_base { public: void clear(); }; }
class C3DVector;
typedef std::pair<float, std::list<C3DVector, std::allocator<C3DVector> > > CPointListEntry;

static int g_baseCalls = 0;
static int g_freeCalls = 0;
static void* g_freed = 0;

template <> void std::_List_base<CPointListEntry, std::allocator<CPointListEntry> >::clear() { ++g_baseCalls; }   // 0x00850280, under the row's spelling
static int g_free_hook = 0;   // the CRT frees its own blocks before main: count only the frees under test
extern "C" void __cdecl free(void* p)
{
    if (!g_free_hook) return; ++g_freeCalls; g_freed = p; }

void __fastcall CActiveFile_OnReadFinished(CActiveFile* self, int edx);

int main()
{
    g_free_hook = 1;   // from here on free() is the hooked MSVCR71 free (0x00BFEA14)
    // Case 1: non-null buffer -> base called, free called on that buffer
    int dummy = 7;
    CActiveFile a; a.m_buf = &dummy;
    g_baseCalls = g_freeCalls = 0; g_freed = 0;
    CActiveFile_OnReadFinished(&a, 0);
    bool ok1 = (g_baseCalls == 1) && (g_freeCalls == 1) && (g_freed == &dummy);

    // Case 2: null buffer -> base called, free NOT called
    CActiveFile b; b.m_buf = 0;
    g_baseCalls = g_freeCalls = 0; g_freed = 0;
    CActiveFile_OnReadFinished(&b, 0);
    bool ok2 = (g_baseCalls == 1) && (g_freeCalls == 0);

    if (ok1 && ok2) { printf("ONREADFINISHED_OK\n"); return 0; }
    printf("FAIL b=%d f=%d\n", g_baseCalls, g_freeCalls);
    return 1;
}