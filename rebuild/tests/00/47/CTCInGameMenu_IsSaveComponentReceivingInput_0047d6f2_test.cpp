// Behaviour test for 0x0047D6F2: CTCInGameMenu::IsSaveMenuReceivingInput() const -- whether a child "COMPONENT_SAVE" of a component goes to state 3
// Up to three components with up to three children, null ones among them; every list that was filled is emptied again.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" bool __fastcall Function(const void* self);
#pragma comment(linker, "/alternatename:@Function@4=?IsSaveMenuReceivingInput@CTCInGameMenu@@QBE_NXZ")
struct Node { Node *next, *prev; void* component; }; struct Child { void** table; long state; };
static void *g_table[0x60], *g_childTable[0x60]; static struct Component { void** table; int index; } g_component[3]; static Child g_child[3][3]; static void* g_list[3]; static unsigned char g_menu[0x100]; static int g_fill, g_lists, g_cleared, g_open; static char g_shape[3][4];
static void __stdcall Wrong() { CHECK(!"wrong slot"); }
static long __fastcall State(Child* self) { CHECK(self->table == g_childTable); return self->state; }
static void __fastcall Find(Component* self, void*, long name, Node** list) { CHECK(name == 0x1234 && self->table == g_table && (*list)->next == *list && (*list)->prev == *list); ++g_lists; ++g_open; Node* head = *list;
    for (const char* s = g_shape[self->index]; *s; ++s) { Node* node = new Node; int k = s - g_shape[self->index]; node->component = *s == '0' ? 0 : &g_child[self->index][k]; g_child[self->index][k].table = g_childTable; g_child[self->index][k].state = *s - '0'; node->next = head; node->prev = head->prev; head->prev->next = node; head->prev = node; } }
extern "C" void* __fastcall Name(long* self, void*, const char* text, long length) { CHECK(!strcmp(text, "COMPONENT_SAVE") && length == -1); *self = 0x1234; return self; }
extern "C" void __fastcall Clear(Node** list) { ++g_cleared; --g_open; Node *head = *list, *node = head->next; while (node != head) { Node* next = node->next; delete node; node = next; } head->next = head->prev = head; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@Name@16")
#pragma comment(linker, "/alternatename:?clear@?$_List_base@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@QAEXXZ=@Clear@4")
int main()
{
    char* const level = Here();
    static const char* shapes[] = { "", "1", "3", "0", "03", "13", "20", "123", "000", "214", "030" }; int i, a, b, c; for (i = 0; i < 0x60; ++i) g_table[i] = g_childTable[i] = (void*)Wrong; g_table[5] = (void*)Find; g_childTable[0x57] = (void*)State;
    for (i = 0; i < 3; ++i) { g_component[i].table = g_table; g_component[i].index = i; g_list[i] = &g_component[i]; } At<void**>(g_menu, 0x58) = g_list;
    for (int count = 0; count <= 3; ++count) for (a = 0; a < 11; ++a) for (b = 0; b < 11; ++b) for (c = 0; c < 11; ++c) {
        strcpy(g_shape[0], shapes[a]); strcpy(g_shape[1], shapes[b]); strcpy(g_shape[2], shapes[c]); At<void**>(g_menu, 0x5C) = g_list + count; g_lists = g_cleared = 0; int want = -1; for (i = 0; i < count && want < 0; ++i) if (strchr(g_shape[i], '3')) want = i;
        Dirty(); CHECK(Function(g_menu) == (want >= 0)); CHECK(g_lists == (want >= 0 ? want + 1 : count) && g_cleared == g_lists && !g_open);
    }
    CHECK(Here() == level);
    printf(g_fails ? "0047d6f2_TEST FAIL\n" : "0047d6f2_TEST PASS\n");
    return g_fails ? 1 : 0;
}
