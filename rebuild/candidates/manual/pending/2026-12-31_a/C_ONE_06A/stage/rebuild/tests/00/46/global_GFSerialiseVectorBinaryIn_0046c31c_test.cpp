// Behaviour test for 0x0046C31C GFSerialiseVectorBinaryIn<CObjectFamilyEntry>: links the row's object; the row and its callees are bound by their linker names.
#pragma comment(linker, "/alternatename:?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z=@overflow@16")
#pragma comment(linker, "/alternatename:?resize@?$vector@VCObjectFamilyEntry@@V?$allocator@VCObjectFamilyEntry@@@std@@@std@@QAEXIABVCObjectFamilyEntry@@@Z=@resize@16")
#pragma comment(linker, "/alternatename:?TransferBinaryIn@?$CPersistTraits@VCObjectFamilyEntry@@@@QAEXAAVCMemoryDataInputStream@@AAVCObjectFamilyEntry@@@Z=@element@16")
#pragma comment(linker, "/alternatename:@row@8=??$GFSerialiseVectorBinaryIn@VCObjectFamilyEntry@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@VCObjectFamilyEntry@@V?$allocator@VCObjectFamilyEntry@@@std@@@std@@@Z")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) if (!(x)) { printf("FAIL case %d line %d\n", g_case, __LINE__); return 1; }
static int g_case;
struct Stream { void* vptr; long position, sourceLength; const unsigned char* chunk; long chunkPosition, chunkLength; void* source; };
struct Vec { unsigned char* first; unsigned char* last; unsigned char* end; };
static unsigned char g_buf[64]; static Vec* g_vec; static Stream* g_stream; static int g_resizes, g_over, g_elems, g_bad; static unsigned g_n; static long g_overcount;
extern "C" void __fastcall row(Stream* stream, Vec* out);
extern "C" void __fastcall overflow(Stream* t, void*, unsigned char* to, long size) { ++g_over; if (t != g_stream || size != 4 || g_resizes) ++g_bad; else memcpy(to, &g_overcount, 4); }
extern "C" void __fastcall resize(Vec* t, void*, unsigned n, const long* x) { ++g_resizes; g_n = n; if (t != g_vec) ++g_bad; if (x[0] != 0 || x[1] != 0) ++g_bad; t->first = g_buf; t->last = g_buf + n * 8; t->end = g_buf + sizeof g_buf; }
extern "C" void __fastcall element(void*, void*, Stream* s, long* out) { if (s != g_stream || (unsigned char*)out != g_buf + 8 * g_elems || g_resizes != 1) ++g_bad; out[0] = 500 + g_elems; out[1] = 900 + g_elems++; }

int main()
{
    for (int over = 0; over < 2; ++over) for (int n = 0; n <= 6; ++n) for (int base = 0; base < 2; ++base) {
        ++g_case;
        unsigned char data[8]; memset(data, 0x77, sizeof data); long count = n; memcpy(data, &count, 4); g_overcount = n;
        Stream s = { (void*)1, base ? 0x7ffffffb : 100, 900, data, 55, over ? 3 : base ? 4 : 8, (void*)2 }, was = s; Vec v = { 0, 0, 0 };
        g_vec = &v; g_stream = &s; g_resizes = g_over = g_elems = g_bad = 0; memset(g_buf, 0xEE, sizeof g_buf);
        row(&s, &v);
        CHECK(g_bad == 0 && g_resizes == 1 && g_n == (unsigned)n && g_over == over && g_elems == n);
        if (!over) { was.position += 4; was.chunk += 4; was.chunkLength -= 4; }
        CHECK(memcmp(&s, &was, sizeof s) == 0);
        CHECK(v.first == g_buf && v.last == g_buf + n * 8);
        for (int i = 0; i < 64 / 8; ++i) { const long* e = (const long*)(g_buf + i * 8); if (i < n) { CHECK(e[0] == 500 + i && e[1] == 900 + i); } else CHECK(e[0] == (long)0xEEEEEEEE); }
    }
    puts("0046c31c_TEST PASS");
    return 0;
}
