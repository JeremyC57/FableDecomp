// Behaviour test for 0x00579A1C, the copy constructor of std::list<long>, linked with the row's own object: the new list has a head node of its own and a new node for
// every element of the other list, in the same order and with both links; the other list is read only.
#pragma comment(linker, "/alternatename:@Copy@12=??0?$list@JV?$allocator@J@std@@@std@@QAE@ABV01@@Z")
#include <stdio.h>
#include <stdlib.h>
struct SNode { SNode* Next; SNode* Previous; long Value; };                    // STLport 4.6: a list object is one pointer to its head node
extern "C" void* __fastcall Copy(SNode** self, int, SNode* const* other);
static int g_line = 0;
#define NEED(x) if (!(x)) { if (!g_line) g_line = __LINE__; }
int main()
{
    static const long value[5] = { 7, 0, -1, 7, 0x12345678 };
    for (int count = 0; count <= 5; ++count) {
        SNode from[6]; int i;                                                  // from[count] is the head of the other list
        for (i = 0; i <= count; ++i) { from[i].Next = &from[i == count ? 0 : i + 1]; from[i].Previous = &from[i == 0 ? count : i - 1]; from[i].Value = i < count ? value[i] : 0x5a5a; }
        SNode* other = &from[count]; SNode* made[3] = { (SNode*)0x11, (SNode*)0x22, (SNode*)0x33 };
        NEED(Copy(&made[1], 0, &other) == &made[1]);
        NEED(made[0] == (SNode*)0x11 && made[2] == (SNode*)0x33 && other == &from[count]);
        SNode* head = made[1]; SNode* last = head; SNode* n = head->Next; NEED(head != other);
        for (i = 0; i < count && n != head; ++i) { NEED(n->Value == value[i] && n->Previous == last && (n < from || n > from + 5)); last = n; n = n->Next; }
        NEED(i == count && n == head && head->Previous == last);
        for (i = 0; i <= count; ++i) NEED(from[i].Next == &from[i == count ? 0 : i + 1] && from[i].Previous == &from[i == 0 ? count : i - 1] && from[i].Value == (i < count ? value[i] : 0x5a5a));
        n = head->Next; while (n != head) { SNode* next = n->Next; free(n); n = next; } free(head);
        if (g_line) break;
    }
    if (g_line) { printf("FAIL line %d\n", g_line); return 1; }
    printf("00579a1c_TEST PASS\n"); return 0;
}
