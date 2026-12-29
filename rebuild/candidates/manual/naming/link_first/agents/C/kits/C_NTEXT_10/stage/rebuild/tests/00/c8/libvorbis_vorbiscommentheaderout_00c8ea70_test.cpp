// Behaviour test for 0x00C8EA70 vorbis_commentheader_out(vc, op) of info.c: pack the comments and hand out a copy of the buffer, linked with the row object.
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
    vorbis_comment vc = { 0, 0, 0, 0 }; ogg_packet op; memset(&op, 0x77, sizeof(op));
    bool ok = vorbis_commentheader_out(&vc, &op) == 0 && g_inited == 1 && g_same && g_n > 8 && g_malloc == 1 && g_size == 9;
    ok &= op.packet == g_block && memcmp(g_block, "012345678\0", 10) == 0 && op.bytes == 9 && op.b_o_s == 0 && op.e_o_s == 0 && op.granulepos == 0;
    ok &= op.packetno == 0x7777777777777777i64;
    std::printf(ok ? "00c8ea70_TEST PASS\n" : "00c8ea70_TEST FAIL\n");
    return ok ? 0 : 1;
}
