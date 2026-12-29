// Behaviour test for 0x00C8E790 _vorbis_pack_comment(opb, vc) of info.c, reached through vorbis_commentheader_out: the comment header, linked with the row object.
#include <cstdio>
#include <cstring>

struct oggpack_buffer { long endbyte; int endbit; unsigned char* buffer; unsigned char* ptr; long storage; };
static unsigned long g_value[80]; static int g_bits[80]; static int g_n = 0; static oggpack_buffer* g_opb = 0; static bool g_same = true;
extern "C" void __fastcall oggpack_write(oggpack_buffer* b, unsigned long value, int bits)   // stub: records the fields
{
    if (g_n == 0) g_opb = b; else g_same &= g_opb == b;
    if (g_n < 80) { g_value[g_n] = value; g_bits[g_n] = bits; }
    ++g_n;
}
static bool Field(int i, unsigned long value, int bits) { return i < g_n && g_value[i] == value && g_bits[i] == bits; }
struct vorbis_comment { char** user_comments; int* comment_lengths; int comments; char* vendor; };
struct ogg_packet { unsigned char* packet; long bytes; long b_o_s; long e_o_s; __int64 granulepos; __int64 packetno; };
static unsigned char g_store[] = "012345678"; static int g_inited = 0;
extern "C" void __fastcall oggpack_writeinit(oggpack_buffer* b) { ++g_inited; g_opb = b; b->buffer = g_store; }   // stubs
extern "C" long __fastcall oggpack_bytes(oggpack_buffer* b) { return b->buffer == g_store ? 9 : -1; }
static int g_malloc = 0; static unsigned int g_size = 0; static unsigned char g_block[16];
static void* __cdecl Malloc(size_t size) { ++g_malloc; g_size = size; return g_block; }
extern "C" void* (__cdecl* _imp__malloc)(size_t) = Malloc;                          // the import the row calls through
extern "C" int __fastcall vorbis_commentheader_out(vorbis_comment* vc, ogg_packet* op);

int main()
{
    char a[] = "A=1"; char* list[2] = { a, 0 }; int lengths[2] = { 3, 0 }; vorbis_comment vc = { list, lengths, 2, 0 };
    ogg_packet op; memset(&op, 0x77, sizeof(op));
    const char vendor[] = "Xiph.Org libVorbis I 20030909"; int v = (int)strlen(vendor), i;
    bool ok = vorbis_commentheader_out(&vc, &op) == 0 && g_same;
    ok &= Field(0, 3, 8) && Field(7, v, 32) && Field(8 + v, 2, 32);
    for (i = 0; i < 6; ++i) ok &= Field(1 + i, "vorbis"[i], 8);
    for (i = 0; i < v; ++i) ok &= Field(8 + i, vendor[i], 8);
    ok &= Field(9 + v, 3, 32) && Field(10 + v, 'A', 8) && Field(11 + v, '=', 8) && Field(12 + v, '1', 8);
    ok &= Field(13 + v, 0, 32) && Field(14 + v, 1, 1) && g_n == 15 + v;       // an empty comment is a length of zero
    std::printf(ok ? "00c8e790_TEST PASS\n" : "00c8e790_TEST FAIL\n");
    return ok ? 0 : 1;
}
