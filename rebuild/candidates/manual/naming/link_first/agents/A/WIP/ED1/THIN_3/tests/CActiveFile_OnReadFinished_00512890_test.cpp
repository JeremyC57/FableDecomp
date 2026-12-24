// Behaviour test for 0x00512890 std::_List_base<CIntelligentPointer<CThingAICreature> >::~_List_base(): destroy each element, free its node, then free the head node.
// It links the row object (whose unit is 0x006DDB80) and calls the row's own function through a linker alias; the elements are
// test objects whose first virtual function counts the calls.
#include <cstdio>
#include <cstdlib>

static void* g_freed[8]; static int g_frees = 0; static int g_hook = 0;
extern "C" void __cdecl free(void* p) { if (g_hook && g_frees < 8) g_freed[g_frees++] = p; }   // the CRT frees its own blocks before main

// The other functions of the unit's object refer to these; the row's function reaches none of them.
class CTCBase { public: virtual ~CTCBase(); void RemoveFromGlobalTCs(); };
CTCBase::~CTCBase() { printf("FAIL unexpected call\n"); exit(3); }
void CTCBase::RemoveFromGlobalTCs() { printf("FAIL unexpected call\n"); exit(3); }

static int g_destroyed = 0; static int g_flags = 0;
struct Element { virtual void Destroy(unsigned int flags) { ++g_destroyed; g_flags |= flags; } int Rest[4]; };
struct Node { Node* Next; Node* Prev; Element Data; };
struct List { Node* Head; };

extern "C" void __fastcall ListDtor_00512890(List* self);
#pragma comment(linker, "/alternatename:@ListDtor_00512890@4=??1?$_List_base@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@QAE@XZ")

int main()
{
    Node head, a, b; List l; l.Head = &head;
    head.Next = &a; a.Next = &b; b.Next = &head; head.Prev = &b; b.Prev = &a; a.Prev = &head;
    g_hook = 1;
    ListDtor_00512890(&l);
    bool two = g_destroyed == 2 && g_flags == 0 && g_frees == 3 && g_freed[0] == &a && g_freed[1] == &b && g_freed[2] == &head;

    g_destroyed = 0; g_frees = 0; head.Next = head.Prev = &head;
    ListDtor_00512890(&l);
    bool empty = g_destroyed == 0 && g_frees == 1 && g_freed[0] == &head;
    g_hook = 0;

    if (two && empty) printf("00512890_TEST PASS\n");
    else printf("FAIL two=%d empty=%d destroyed=%d frees=%d\n", two, empty, g_destroyed, g_frees);
    return 0;
}
