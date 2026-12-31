// Behaviour test for 0x0047C420 vector<CHeroLogBook::CQuestObjectiveDesc>::push_back: links the row's object; the row and its callees are bound by their linker names.
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@VCQuestObjectiveDesc@CHeroLogBook@@V?$allocator@VCQuestObjectiveDesc@CHeroLogBook@@@std@@@std@@IAEXPAVCQuestObjectiveDesc@CHeroLogBook@@ABV34@ABU__false_type@2@I_N@Z=@overflow@28")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@copy_string@12")
#pragma comment(linker, "/alternatename:@row@12=?push_back@?$vector@VCQuestObjectiveDesc@CHeroLogBook@@V?$allocator@VCQuestObjectiveDesc@CHeroLogBook@@@std@@@std@@QAEXABVCQuestObjectiveDesc@CHeroLogBook@@@Z")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) if (!(x)) { printf("FAIL case %d line %d\n", g_case, __LINE__); return 1; }
static int g_case;
struct Vec { unsigned char* first; unsigned char* last; unsigned char* end; };
static Vec* g_vec; static const void* g_x; static int g_over, g_bad, g_copies;
extern "C" void __fastcall row(Vec* t, void*, const void* x);
extern "C" void __fastcall overflow(Vec* t, void*, void* pos, const void* x, const void* tag, unsigned n, unsigned char at_end) { ++g_over; if (t != g_vec || pos != t->last || x != g_x || !tag || n != 1 || at_end != 1) ++g_bad; }
extern "C" void* __fastcall copy_string(long* t, void*, const long* from) { ++g_copies; if (from != (const long*)g_x + 1) ++g_bad; *t = *from + 1; return t; }

int main()
{
    unsigned char buf[12 * 5]; long x[4] = { 71, 72, 1, 0 };
    for (int room = 0; room < 5; ++room) for (int used = 0; used <= room; ++used) {
        ++g_case; memset(buf, 0xEE, sizeof buf);
        Vec v = { buf, buf + used * 12, buf + room * 12 }; g_vec = &v; g_x = x; g_over = g_bad = g_copies = 0;
        row(&v, 0, x);
        CHECK(g_bad == 0 && g_over == (used == room) && v.first == buf && v.end == buf + room * 12 && v.last == buf + (used + (used != room)) * 12);
        for (int i = 0; i < 5; ++i) { const long* e = (const long*)(buf + i * 12); if (i == used && used != room) { CHECK(g_copies == 1 && e[0] == 71 && e[1] == 73 && ((const unsigned char*)e)[8] == 1); } else for (int b = 0; b < 12; ++b) CHECK(((const unsigned char*)e)[b] == 0xEE); }
    }
    Vec z = { 0, 0, buf }; g_vec = &z; g_over = g_bad = 0; memset(buf, 0xEE, sizeof buf); row(&z, 0, x);   // a null end pointer: nothing is built, the end still moves
    CHECK(g_over == 0 && z.first == 0 && z.last == (unsigned char*)12 && z.end == buf && buf[0] == 0xEE);
    puts("0047c420_TEST PASS");
    return 0;
}
