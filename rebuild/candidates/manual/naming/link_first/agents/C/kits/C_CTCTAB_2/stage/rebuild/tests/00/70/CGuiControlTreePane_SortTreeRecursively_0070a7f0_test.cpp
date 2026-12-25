// Behaviour test for 0x0070A7F0 std::_List_base<CTCTextureDecal::CEntry>::~_List_base(). It links the row's own object.
// Expected from Fable.exe: every element node and then the head node is freed, for a list of three and for an empty one; no other block is touched.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CTCTEXTUREDECAL
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE            // the function under test is only declared here
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CEngineTextureDecal.h"
#include "engine/CTCTextureDecal.h"
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
// True while the block is allocated: the process heap knows a freed block no more.
extern "C" __declspec(dllimport) int __stdcall HeapValidate(void* heap, unsigned long flags, const void* block);
static bool Allocated(void* block) { return HeapValidate((void*)_get_heap_handle(), 0, block) != 0; }
struct Node { Node* next; Node* prev; };
typedef std::_List_base<CTCTextureDecal::CEntry, std::allocator<CTCTextureDecal::CEntry > > ListBase;
int main()
{
    for (int count = 0; count <= 3; count += 3) {
        Node* node[4]; int i;                                              // node[0] is the head
        for (i = 0; i <= count; ++i) node[i] = (Node*)calloc(1, 0x20);
        for (i = 0; i <= count; ++i) { node[i]->next = node[(i + 1) % (count + 1)]; node[i]->prev = node[(i + count) % (count + 1)]; }
        void* other = malloc(0x20); void* words[1]; words[0] = node[0];
        ((ListBase*)words)->~ListBase();
        for (i = 0; i <= count; ++i) CHECK(!Allocated(node[i]));
        CHECK(Allocated(other));
    }
    if (g_fails) return 1;
    printf("PASS_0070a7f0\n");
    return 0;
}
