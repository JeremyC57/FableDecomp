// Behaviour test for 0x004EBE62, _Vector_base<C2DVector>::_Vector_base(n, allocator), linked with the row's object: a block of n points of 8 bytes, begin and end at its start,
// the end of the storage behind it; no block for no points.
#include <stdlib.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

// Every call the function makes is written down as text and compared with what is wanted.
static char g_log[2048];
static void Note(const char* text, ...)
{
    size_t used = strlen(g_log); if (used > sizeof g_log - 80) return;
    va_list list; va_start(list, text); _vsnprintf(g_log + used, sizeof g_log - used - 1, text, list); va_end(list);
}

static float g_block[16];
struct Base { char* first; char* last; char* end; unsigned long behind; };
static int g_watch = 0;
static unsigned long g_pool[0x4000];
static size_t g_used = 0;
extern "C" void* __cdecl malloc(size_t size)
{
    if (g_watch) { Note("malloc %u; ", (unsigned)size); return g_block; }
    void* p = g_pool + g_used; g_used += (size + 7) / 8 * 2;           // for the C library itself
    return g_used > sizeof g_pool / 4 ? 0 : p;
}
extern "C" void* __fastcall Construct(Base* self, int, unsigned n, const void* allocator);
#pragma comment(linker, "/alternatename:@Construct@16=??0?$_Vector_base@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@QAE@IABV?$allocator@VC2DVector@@@1@@Z")

static bool Try(unsigned n, char* block, const char* want)
{
    Base b; char allocator = 0; memset(&b, 0x5a, sizeof b); g_log[0] = 0; g_watch = 1; void* r = Construct(&b, 0, n, &allocator); g_watch = 0;
    if (r == &b && b.first == block && b.last == block && b.end == block + n * 8 && b.behind == 0x5a5a5a5a && strcmp(g_log, want) == 0) return true;
    printf("FAIL %u points: %s\n", n, g_log); return false;
}
int main()
{
    if (!Try(5, (char*)g_block, "malloc 40; ") || !Try(1, (char*)g_block, "malloc 8; ") || !Try(0, 0, "")) return 1;
    printf("004ebe62_TEST PASS\n");
    return 0;
}
