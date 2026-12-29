// Behaviour test for 0x00C8E200 _vorbis_unpack_comment(vc, opb) of info.c: the comment header, linked with the row object.
#include <cstdio>
#include <cstring>
#include <cstdlib>

struct oggpack_buffer { long endbyte; int endbit; unsigned char* buffer; unsigned char* ptr; long storage; };
static long g_in[80]; static int g_want[80]; static int g_count = 0, g_pos = 0; static bool g_bitsok = true; static oggpack_buffer* g_opb = 0;
static void Put(long value, int bits) { g_in[g_count] = value; g_want[g_count] = bits; ++g_count; }
extern "C" long __fastcall oggpack_read(oggpack_buffer* b, int bits)   // stub: hands out the prepared fields and checks their widths
{
    if (g_pos >= g_count) { g_bitsok = false; return -1; }
    g_bitsok &= g_want[g_pos] == bits && b == g_opb;
    return g_in[g_pos++];
}
struct vorbis_comment { char** user_comments; int* comment_lengths; int comments; char* vendor; };
static int g_cleared = 0, g_calloc = 0;
extern "C" void __fastcall vorbis_comment_clear(vorbis_comment*) { ++g_cleared; }   // stub
static void* __cdecl Calloc(size_t n, size_t size) { ++g_calloc; return calloc(n, size); }
extern "C" void* (__cdecl* _imp__calloc)(size_t, size_t) = Calloc;                  // the import the row calls through
extern "C" int __cdecl _vorbis_unpack_comment_caller(vorbis_comment* vc, oggpack_buffer* opb);

static void PutText(const char* s) { Put((long)strlen(s), 32); while (*s) Put(*s++, 8); }

int main()
{
    static oggpack_buffer opb; vorbis_comment vc; memset(&vc, 0, sizeof(vc)); g_opb = &opb;
    PutText("Xiph"); Put(2, 32); PutText("A=1"); PutText("title"); Put(1, 1);
    bool ok = _vorbis_unpack_comment_caller(&vc, &opb) == 0 && g_cleared == 0 && g_pos == g_count && g_calloc == 5;
    ok = ok && strcmp(vc.vendor, "Xiph") == 0 && vc.comments == 2 && strcmp(vc.user_comments[0], "A=1") == 0 && strcmp(vc.user_comments[1], "title") == 0
        && vc.user_comments[2] == 0 && vc.comment_lengths[0] == 3 && vc.comment_lengths[1] == 5;
    g_count = g_pos = 0; PutText("X"); Put(0, 32); Put(0, 1);              // no framing bit
    ok &= _vorbis_unpack_comment_caller(&vc, &opb) == -133 && g_cleared == 1 && g_pos == g_count;
    g_count = g_pos = 0; g_calloc = 0; Put(-1, 32);                        // a negative vendor length
    ok &= _vorbis_unpack_comment_caller(&vc, &opb) == -133 && g_cleared == 2 && g_calloc == 0;
    g_count = g_pos = 0; PutText(""); Put(-1, 32);                         // a negative count
    ok &= _vorbis_unpack_comment_caller(&vc, &opb) == -133 && g_cleared == 3;
    g_count = g_pos = 0; PutText(""); Put(1, 32); Put(-1, 32);             // a negative comment length
    ok &= _vorbis_unpack_comment_caller(&vc, &opb) == -133 && g_cleared == 4 && g_bitsok;
    std::printf(ok ? "00c8e200_TEST PASS\n" : "00c8e200_TEST FAIL\n");
    return ok ? 0 : 1;
}
