// Behaviour test for 0x005D85DE: std::vector<NUISystem::CComponent*>::vector(const vector&)
// linked with the row's own object; std::__copy_trivial is the test's own function.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct SVector { void** Start; void** Finish; void** EndOfStorage; };
static int g_copies;
extern "C" void* __fastcall CopyTrivial(const void* first, const void* last, void* result) { ++g_copies; size_t n = (const char*)last - (const char*)first; if (n) memmove(result, first, n); return (char*)result + n; }
#pragma comment(linker, "/alternatename:?__copy_trivial@std@@YIPAXPBX0PAX@Z=@CopyTrivial@12")
extern "C" SVector* __fastcall Function(SVector* self, int, const SVector* from);
#pragma comment(linker, "/alternatename:@Function@12=??0?$vector@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@QAE@ABV01@@Z")
int main()
{
    void* items[6]; for (int i = 0; i < 6; ++i) items[i] = items + i;
    for (int n = 0; n <= 5; ++n) {
        SVector from = { items, items + n, items + 6 }, to = { (void**)1, (void**)2, (void**)3 }; g_copies = 0;       // spare room in the source is not copied
        CHECK(Function(&to, 0, &from) == &to && g_copies == 1);
        CHECK(to.Finish - to.Start == n && to.EndOfStorage == to.Finish && to.Start != items);
        for (int k = 0; k < n; ++k) CHECK(to.Start[k] == items[k]);
        CHECK(from.Start == items && from.Finish == items + n && from.EndOfStorage == items + 6);
    }
    printf(g_fails ? "005d85de_TEST FAIL\n" : "005d85de_TEST PASS\n");
    return g_fails ? 1 : 0;
}
