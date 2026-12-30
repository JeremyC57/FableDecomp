#include <cstdio>

struct CActiveFile { void* m0; };

static int g_frame_called = 0;
static void* g_freed = (void*)0;

class CTCHeroOnlineScoreboard { public: class CClanInfo; };
namespace std { template <class T> class allocator; template <class T, class A> class _List_base;
template <> class _List_base<CTCHeroOnlineScoreboard::CClanInfo, allocator<CTCHeroOnlineScoreboard::CClanInfo> > { public: void clear(); }; }
void std::_List_base<CTCHeroOnlineScoreboard::CClanInfo, std::allocator<CTCHeroOnlineScoreboard::CClanInfo> >::clear() { g_frame_called++; }   // 0x00566DC0
static int g_free_hook = 0;   // the CRT frees its own blocks before main: count only the frees under test
extern "C" void __cdecl free(void* p)
{
    if (!g_free_hook) return; g_freed = p; }

void __fastcall dtor_00567f80(CActiveFile* self);

int main()
{
    g_free_hook = 1;   // from here on free() is the hooked MSVCR71 free (0x00BFEA14)
    int dummy = 0;
    CActiveFile a; a.m0 = &dummy;
    dtor_00567f80(&a);
    bool ok1 = (g_frame_called == 1) && (g_freed == &dummy);

    g_frame_called = 0; g_freed = (void*)0;
    CActiveFile b; b.m0 = (void*)0;
    dtor_00567f80(&b);
    bool ok2 = (g_frame_called == 1) && (g_freed == (void*)0);

    if (ok1 && ok2) printf("00567f80_TEST PASS\n");
    else printf("FAIL f=%d freed=%p\n", g_frame_called, g_freed);
    return 0;
}