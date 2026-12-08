// Behaviour test for 0x00593A08 std::list<NUISystem::CEditBox*>::~list: `~list() { }` leaves all the work to the base destructor, run
// once on the same object (model: a list deriving from a logging base).
// Pass: 00593a08_TEST PASS
#include <cstdio>
static int g_calls = 0; static const void* g_this = 0;
struct ListBase { void* node; ~ListBase() { ++g_calls; g_this = this; } };
struct List : ListBase { ~List() { } };
int main()
{
    List* l = new List; const void* b = static_cast<ListBase*>(l);
    delete l;
    if (g_calls != 1 || g_this != b) { std::printf("00593a08_TEST FAIL\n"); return 1; }
    std::printf("00593a08_TEST PASS\n"); return 0;
}