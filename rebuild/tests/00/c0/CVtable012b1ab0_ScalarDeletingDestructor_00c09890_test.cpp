// Behaviour test for 0x00C09890: the scalar deleting destructor runs the destructor once and frees the object once
#include <cstdio>
#include <cstdlib>
#include <new>
static int g_freed = 0, g_dead = 0;
void operator delete(void* p) { ++g_freed; std::free(p); }
struct CListRoot { virtual int IsEqual() = 0; virtual ~CListRoot() { ++g_dead; } };
struct CListOfOne : public CListRoot { virtual int IsEqual() { return 1; } };
int main()
{
    CListRoot* list = new (std::malloc(sizeof(CListOfOne))) CListOfOne;
    bool ok = list->IsEqual() == 1 && g_dead == 0;
    delete list;
    ok = ok && g_dead == 1 && g_freed == 1;
    if (!ok) { std::printf("00c09890_TEST FAIL\n"); return 1; }
    std::printf("00c09890_TEST PASS\n");
    return 0;
}
