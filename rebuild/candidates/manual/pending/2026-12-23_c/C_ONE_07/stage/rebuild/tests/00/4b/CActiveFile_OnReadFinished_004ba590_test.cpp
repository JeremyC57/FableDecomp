#include <stdio.h>

class CQuestManager { public: class CBoast; };
namespace std {
template <class T> class allocator;
template <class T, class A> class _List_base { public: void* _M_node; void clear(); ~_List_base(); };
template <class T, class A> class list : public _List_base<T, A> { public: ~list(); };   // 0x004BA590, in the row's object
}
typedef std::allocator<CQuestManager::CBoast> CBoastAllocator;
typedef std::list<CQuestManager::CBoast, CBoastAllocator> CBoastList;
struct CListMemory { void* firstMember; };   // the list's one pointer, without its destructor

static int g_baseCalls = 0;
static void* g_freed = (void*)0;
static int g_freeCalls = 0;

template <> void std::_List_base<CQuestManager::CBoast, CBoastAllocator>::clear() { g_baseCalls++; }   // 0x004B8C00
static int g_free_hook = 0;   // the CRT frees its own blocks before main: count only the frees under test
extern "C" void __cdecl free(void* p)
{
    if (!g_free_hook) return; g_freed = p; g_freeCalls++; }

static void Destroy(CListMemory* memory) { ((CBoastList*)memory)->~CBoastList(); }

int main() {
    g_free_hook = 1;   // from here on free() is the hooked MSVCR71 free (0x00BFEA14)
    // Case 1: firstMember non-null -> base called, helper called with member
    CListMemory a;
    int dummy = 42;
    a.firstMember = &dummy;
    g_baseCalls = 0; g_freeCalls = 0; g_freed = (void*)0;
    Destroy(&a);
    if (g_baseCalls != 1) { printf("FAIL base1\n"); return 1; }
    if (g_freeCalls != 1) { printf("FAIL free1\n"); return 1; }
    if (g_freed != &dummy) { printf("FAIL freed1\n"); return 1; }

    // Case 2: firstMember null -> base called, helper NOT called
    CListMemory b;
    b.firstMember = (void*)0;
    g_baseCalls = 0; g_freeCalls = 0;
    Destroy(&b);
    if (g_baseCalls != 1) { printf("FAIL base2\n"); return 1; }
    if (g_freeCalls != 0) { printf("FAIL free2\n"); return 1; }

    printf("004ba590_TEST PASS\n");
    return 0;
}