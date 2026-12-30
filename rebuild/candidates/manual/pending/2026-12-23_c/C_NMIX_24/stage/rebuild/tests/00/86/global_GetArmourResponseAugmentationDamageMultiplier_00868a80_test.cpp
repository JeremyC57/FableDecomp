// Behaviour test of 0x00868A80: the multiplier becomes the sum of the responses of the armours, weighted with their part of the total weight; an armour without an entry answers 1
// The source of the row is compiled here: names of its unnamed namespace hold the path of the file, so no other object can bind them.
#include "../src/compiled/00/86/global_GetArmourResponseAugmentationDamageMultiplier_00868a80.cpp"
#define ROW "00868a80"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int g_bad, g_live;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
// The calls are written down with Did and read back in their order with WAS; END says that none is left.
struct SCall { char What; long A[4]; }; static SCall g_calls[256]; static int g_did, g_read;
static void Did(char what, long a = 0, long b = 0, long c = 0, long d = 0) { SCall x; x.What = what; x.A[0] = a; x.A[1] = b; x.A[2] = c; x.A[3] = d; if (g_did < 256) g_calls[g_did++] = x; }
static void Was(int line, char what, long a = 0, long b = 0, long c = 0, long d = 0)
{
    SCall x = { 0 }; if (g_read < g_did) x = g_calls[g_read]; ++g_read;
    if (x.What != what || x.A[0] != a || x.A[1] != b || x.A[2] != c || x.A[3] != d) { ++g_bad; printf("%s line %d: call %c %lx %lx %lx %lx, not %c %lx %lx %lx %lx\n", ROW, line, x.What ? x.What : '-', x.A[0], x.A[1], x.A[2], x.A[3], what, a, b, c, d); }
}
#define END do { CHECK(g_read == g_did); g_read = g_did = 0; } while (0)
#define WAS Was(__LINE__,
static long& W(void* p, unsigned offset) { return *(long*)((char*)p + offset); }
static float& F(void* p, unsigned offset) { return *(float*)((char*)p + offset); }
// Dirty fills the stack, and heap blocks that it gives back again, with 0x5A before each call of the row's function, so that a start value which is lost shows.
static int g_fill = 0x5A;
static void FillHeap() { static void* p[24][16]; for (int i = 0; i < 24; ++i) for (int k = 0; k < 16; ++k) memset(p[i][k] = malloc(4 * i + 4), 0x5A, 4 * i + 4); for (int n = 0; n < 24 * 16; ++n) free(p[0][n]); }
static void FillRoom() { char room[0x1800]; memset(room, g_fill, sizeof room); FillHeap(); } static void (*Dirty)() = FillRoom;
#define OFFSET 0x3c
// four armours in a tree, each with three entries (keys 2, 4, 6) in the table asked for
static long g_head[4], g_node[4][6], g_def[4][0x18], g_list[4][4], g_entry[4][3][6];
static void Build()
{
    static const float value[4][3] = { { 0.5f, 2, 4 }, { 8, 0.25f, 1 }, { 3, 5, 0.75f }, { 16, 32, 64 } }, weight[4] = { 1, 2, 3, 2 };
    for (int i = 0; i < 4; ++i) {
        g_node[i][4] = (long)g_def[i]; F(g_node[i], 0x14) = weight[i]; g_def[i][OFFSET / 4] = (long)g_list[i]; g_list[i][0] = 0; g_list[i][1] = (long)g_entry[i][1]; g_list[i][2] = (long)g_entry[i][0]; g_list[i][3] = (long)g_entry[i][2];
        for (int k = 0; k < 3; ++k) { long* e = g_entry[i][k]; e[0] = 1; e[1] = (long)(k == 1 ? g_list[i] : g_entry[i][1]); e[2] = e[3] = 0; e[4] = 2 + 2 * k; F(e, 0x14) = value[i][k]; }
        g_entry[i][1][2] = (long)g_entry[i][0]; g_entry[i][1][3] = (long)g_entry[i][2];
    }
    // 1 < 0 < 3 < 2: the root is 0, 1 on its left, 2 on its right, 3 on the left of 2
    g_head[1] = (long)g_node[0]; g_head[2] = (long)g_node[1]; g_head[3] = (long)g_node[2]; g_node[0][1] = (long)g_head; g_node[0][2] = (long)g_node[1]; g_node[0][3] = (long)g_node[2]; g_node[1][1] = g_node[2][1] = (long)g_node[0]; g_node[2][2] = (long)g_node[3]; g_node[3][1] = (long)g_node[2];
}
static void Empty() { g_head[1] = 0; g_head[2] = g_head[3] = (long)g_head; }
int main()
{
    static long weights[3]; weights[0] = (long)g_head; const TArmourWeights& w = *(const TArmourWeights*)weights; float m = 5; Empty(); CHECK((Dirty(), GetArmourResponseAugmentationDamageMultiplier((EObjectAugmentationType)2, w, 8, m)) && m == 0); Build();
    m = 2; CHECK((Dirty(), GetArmourResponseAugmentationDamageMultiplier((EObjectAugmentationType)2, w, 8, m)) && m == (0.5f + 16 + 9 + 32) / 4); m = 1; CHECK((Dirty(), GetArmourResponseAugmentationDamageMultiplier((EObjectAugmentationType)4, w, 4, m)) && m == (2 + 0.5f + 15 + 64) / 4); m = 0.5f; CHECK((Dirty(), GetArmourResponseAugmentationDamageMultiplier((EObjectAugmentationType)6, w, 8, m)) && m == (4 + 2 + 2.25f + 128) / 16);
    m = 3; CHECK((Dirty(), GetArmourResponseAugmentationDamageMultiplier((EObjectAugmentationType)3, w, 8, m)) && m == 3); m = 3; CHECK((Dirty(), GetArmourResponseAugmentationDamageMultiplier((EObjectAugmentationType)7, w, 4, m)) && m == 6); m = 1; CHECK((Dirty(), GetArmourResponseAugmentationDamageMultiplier((EObjectAugmentationType)1, w, 8, m)) && m == 1); g_entry[2][1][4] = 5; m = 1; CHECK((Dirty(), GetArmourResponseAugmentationDamageMultiplier((EObjectAugmentationType)4, w, 8, m)) && m == (2 + 0.5f + 3 + 64) / 8);
    if (g_bad) { printf("00868a80 FAIL\n"); return 1; }
    printf("00868a80_TEST PASS\n");
    return 0;
}
