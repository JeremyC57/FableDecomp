// Behaviour test for 0x004DB68F std::_List_base<CAnimInit>::~_List_base(). It links the row's own object; clear() is a stand-in.
// Expected from Fable.exe: clear() runs once, on this list and while the head node is still allocated; then the head node is freed, and nothing is freed when there is none.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE            // the function under test is only declared here
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CANIMINIT_CTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CAnimInit.h"
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
// True while the block is allocated: the process heap knows a freed block no more.
extern "C" __declspec(dllimport) int __stdcall HeapValidate(void* heap, unsigned long flags, const void* block);
static bool Allocated(void* block) { return HeapValidate((void*)_get_heap_handle(), 0, block) != 0; }
typedef std::_List_base<CAnimInit, std::allocator<CAnimInit > > ListBase;
static void* g_words[1]; static int g_clears;
template<> void ListBase::clear() { ++g_clears; CHECK((void*)this == (void*)g_words && (g_words[0] == 0 || Allocated(g_words[0]))); }
int main()
{
    void* node = malloc(0x34); void* other = malloc(0x34);
    g_words[0] = node; CHECK(Allocated(node));
    ((ListBase*)g_words)->~ListBase();
    CHECK(g_clears == 1 && !Allocated(node) && Allocated(other));
    g_words[0] = 0;
    ((ListBase*)g_words)->~ListBase();
    CHECK(g_clears == 2 && Allocated(other));
    if (g_fails) return 1;
    printf("004db68f_TEST PASS\n");
    return 0;
}
