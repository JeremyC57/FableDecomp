// Test for 0x007B7A70 CTCOverheadDisplay::FrameUpdate: every value of the three lists is one frame older, and those at or below minus the limit are erased and freed.
// The row's own source is compiled in; `free` and the limit are the test's.
#include <stdio.h>
#include "../src/compiled/00/7b/CTCOverheadDisplay_vfunc9_007b7a70.cpp"
struct Node { Node* next; Node* prev; long first; float second; };      // a list node with its value
namespace { extern const float VALUE_DISPLAY_DURATION = 2.0f; }
static void* g_freed[16]; static int g_nfree, g_armed;
extern "C" void __cdecl free(void* p) { if (g_armed) g_freed[g_nfree++] = p; }   /* spy; nodes below are static */
static Node nodes[3][4];
static void build(void** list, Node* hdr, const long* firsts, int n) {
    *list = hdr; hdr->next = hdr->prev = hdr;
    for (int i = 0; i < n; ++i) { Node* x = &hdr[1 + i]; x->first = firsts[i]; x->second = 0.5f * i;
        x->next = hdr; x->prev = hdr->prev; hdr->prev->next = x; hdr->prev = x; }
}
static int count(void* list) { int c = 0; Node* hdr = (Node*)list; for (Node* x = hdr->next; x != hdr; x = x->next) ++c; return c; }
int main() {
    void* d[sizeof(CTCOverheadDisplay) / 4] = { 0 };                     /* DamageValues +0x0c, RepairValues +0x10, RenownValues +0x14 */
    static const long dmg[3] = { 5, -1, 0 };      /* after --: 4 keep, -2 erase (<= -2), -1 keep */
    static const long rep[1] = { -1 };            /* -2 erase */
    static const long ren[2] = { -5, 10 };        /* -6 erase, 9 keep */
    build(&d[3], nodes[0], dmg, 3); build(&d[4], nodes[1], rep, 1); build(&d[5], nodes[2], ren, 2);
    g_armed = 1; ((CTCOverheadDisplay*)d)->CTCOverheadDisplay::FrameUpdate(); g_armed = 0;
    int ok = g_nfree == 3 && g_freed[0] == &nodes[0][2] && g_freed[1] == &nodes[1][1] && g_freed[2] == &nodes[2][1];
    ok = ok && count(d[3]) == 2 && count(d[4]) == 0 && count(d[5]) == 1;
    ok = ok && nodes[0][1].first == 4 && nodes[0][3].first == -1 && nodes[2][2].first == 9;
    ok = ok && nodes[0][1].next == &nodes[0][3] && nodes[0][3].prev == &nodes[0][1] && nodes[0][3].second == 1.0f;
    printf(ok ? "007b7a70_TEST PASS\n" : "007b7a70_TEST FAIL\n"); return ok ? 0 : 1;
}
