// Behaviour test for 0x004DB674 std::_List_base<CAnimInit>::_List_base(const allocator&). It links the row's own object.
// Expected from Fable.exe: a head node of 0x34 bytes, linked to itself both ways, its address in the one word of the list; the constructor returns its object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE            // the function under test is only declared here
#define FABLE_RETAIL_CANIMINIT_CTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CAnimInit.h"
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Node { Node* next; Node* prev; };
typedef std::_List_base<CAnimInit, std::allocator<CAnimInit > > ListBase;
int main()
{
    Node* words[2] = { (Node*)0xABABABAB, (Node*)0xABABABAB };
    std::allocator<CAnimInit > allocator;
    ListBase* list = new (words) ListBase(allocator);
    CHECK((void*)list == (void*)words && words[1] == (Node*)0xABABABAB);
    CHECK(words[0] != 0 && words[0] != (Node*)0xABABABAB && _msize(words[0]) == 0x34);
    CHECK(words[0]->next == words[0] && words[0]->prev == words[0]);
    if (g_fails) return 1;
    printf("CIRCULARINIT_004db674_PASS\n");
    return 0;
}
