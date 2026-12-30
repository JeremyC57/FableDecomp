// Behaviour test for 0x00440B40: std::__destroy_aux for two iterators of a deque<CSubtitleRenderer::CSetTextInfo> -- destroys every element from the first to before the last
// Elements of 28 bytes with four strings, four in a buffer; every start and length over five buffers.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
struct Iterator { unsigned char *at, *first, *last, **node; };
extern "C" void __fastcall Function(const void* tag, Iterator first, Iterator last);
#pragma comment(linker, "/alternatename:@Function@36=??$__destroy_aux@U?$_Deque_iterator@VCSetTextInfo@CSubtitleRenderer@@U?$_Nonconst_traits@VCSetTextInfo@CSubtitleRenderer@@@std@@@std@@@std@@YIXU?$_Deque_iterator@VCSetTextInfo@CSubtitleRenderer@@U?$_Nonconst_traits@VCSetTextInfo@CSubtitleRenderer@@@std@@@0@0ABU__false_type@0@@Z")
static unsigned char g_buffer[5][0x70]; static unsigned char* g_map[6]; static unsigned char* g_seen[100]; static int g_count;
extern "C" void __fastcall Destroy(void* self) { if (g_count < 100) g_seen[g_count] = (unsigned char*)self; ++g_count; }
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@Destroy@4")
static Iterator Make(int index) { Iterator it; it.node = g_map + index / 4; it.first = *it.node; it.last = it.first + 0x70; it.at = it.first + index % 4 * 28; return it; }
int main()
{
    char* const level = Here();
    int i, from, to; for (i = 0; i < 5; ++i) g_map[i] = g_buffer[(i * 2) % 5];
    for (from = 0; from < 20; ++from) for (to = from; to < 20; ++to) { g_count = 0; (Dirty(), Function(0, Make(from), Make(to))); CHECK(g_count == (to - from) * 4);
        for (i = 0; i < g_count && i < 100; ++i) CHECK(g_seen[i] == Make(from + i / 4).at + 12 - i % 4 * 4); }
    CHECK(Here() == level);
    printf(g_fails ? "00440b40_TEST FAIL\n" : "00440b40_TEST PASS\n");
    return g_fails ? 1 : 0;
}
