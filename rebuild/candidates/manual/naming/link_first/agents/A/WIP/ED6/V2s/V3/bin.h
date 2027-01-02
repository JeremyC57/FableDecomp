// ---- The row's own object. BINBYTES is static in bitrate.c, so the test goes through vorbis_bitrate_addblock, which reads every packet size through it.
#define class class_       // a parameter name in the C header
#include "engine/Vorbis.h"
#undef class
extern "C" int __fastcall vorbis_bitrate_addblock(vorbis_block* vb);
extern "C" long __fastcall oggpack_bytes(oggpack_buffer* b) { return b->endbyte; }
extern "C" unsigned char* __fastcall oggpack_get_buffer(oggpack_buffer* b) { return b->buffer; }
extern "C" { double (__cdecl* _imp__floor)(double) = floor; }                                            // the import of floor
namespace row {
enum { SIZE = 6, BINS = 15, MIDDLE = 7 };
static vorbis_info vi; static codec_setup_info ci; static vorbis_dsp_state vd; static private_state ps; static vorbis_block vb; static vorbis_block_internal vbi;
static ogg_uint32_t binned[SIZE * BINS], actual[SIZE]; static long stack_[(SIZE + 1) * BINS * 2], places[SIZE + 1], limits[SIZE + 1]; static oggpack_buffer buffers[SIZE]; static ogg_packet packets[SIZE];
static long Bytes(int block, int bin) { return 200 * (block + 1) + 3 * bin + block * bin; }              // what the markers below mean for one blob
static long Laced(long bytes) { return bytes + bytes / 255 + 1; }
static bool Sums(int first, int last)                                                                    // the stack holds the blocks first .. last
{
    long total = 0; int b, i;
    for (b = first; b <= last; ++b) total += Laced(Bytes(b, MIDDLE));
    if (ps.bms.minmax_acctotal != total) return false;
    for (i = 0; i < BINS; ++i) {
        long low = 0, high = 0; for (b = first; b <= last; ++b) { low += Laced(Bytes(b, i < MIDDLE ? i : MIDDLE)); high += Laced(Bytes(b, i > MIDDLE ? i : MIDDLE)); }
        if (stack_[i] != low || stack_[BINS + i] != high) return false;
    }
    return true;
}
static bool RowObject()
{
    bitrate_manager_state& bm = ps.bms; int b, i;
    vi.rate = 44100; vi.codec_setup = &ci; ci.blocksizes[0] = 256; ci.blocksizes[1] = 2048; vd.vi = &vi; vd.backend_state = &ps; vb.vd = &vd; vb.internal = &vbi;
    bm.queue_binned = binned; bm.queue_actual = actual; bm.queue_size = SIZE; bm.queue_bins = BINS; bm.minmax_binstack = stack_; bm.minmax_posstack = places; bm.minmax_limitstack = limits;
    bm.avg_tail = -1; bm.minmax_sampledesired = 3 * 1024; bm.packetbuffers = buffers; bm.packets = packets; for (i = 0; i <= SIZE; ++i) places[i] = -1;
    for (b = 0; b < 8; ++b) {                                                                            // three long blocks stay in the sums
        unsigned long end = 0; vb.W = 1; vb.sequence = b; vb.opb.endbyte = 10 * b;
        for (i = 0; i < PACKETBLOBS; ++i) { end += Bytes(b, i); vbi.packetblob_markers[i] = end; }
        if (vorbis_bitrate_addblock(&vb) != 0 || !Sums(b < 3 ? 0 : b - 2, b)) return false;
        if (bm.minmax_sampleacc != (unsigned)(b < 3 ? b + 1 : 3) * 1024 || bm.minmax_tail != (b < 3 ? 0 : b - 2) % SIZE || actual[b % SIZE] != (0x80000000u | MIDDLE)) return false;
    }
    return true;
}
}
