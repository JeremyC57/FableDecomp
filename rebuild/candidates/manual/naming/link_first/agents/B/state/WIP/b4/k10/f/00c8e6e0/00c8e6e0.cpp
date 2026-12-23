// libvorbis::_vorbis_pack_info(oggpack_buffer* opb, vorbis_info* vi) -- libvorbis info.c: write the identification header body (packet type 1, "vorbis", version 0, channels, rate, the three bitrates, ilog2 of both block sizes, framing bit); OV_EFAULT when the codec setup is missing
// Vendor-proof: libvorbis-1.0.1(lib/info.c) @_vorbis_pack_info@8 -- 175 bytes verified against Fable.exe 0x00C8E6E0
// Shape (retry1): parked as an "LTCG custom register convention" gap; inside `extern "C" { static __declspec(noinline) }` with a same-TU caller VC7.1 /O2 gives the libvorbis static retail's private register convention itself (chunk 585/586/593 lever).
// Leaf: __vorbis_pack_info
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C8E6E0, 175 bytes. libpk's statically linked Xiph libvorbis 20030909 (lib/info.c). Retail
// convention: opb arrives in EAX and vi in ESI (neither is loaded in the body), and it calls _v_writestring 0x00C8DB80 with opb
// in EBX, the string in ECX and the length in EAX; with _v_writestring's body in the TU as a static VC7.1 /O2 picks both itself.
// ilog2 0x00C8DB60 is info.c's static too (v in ECX): retail has one copy per file (0x00C8DB60, 0x00C8F060, 0x00CA17A0), so its body stands here.
// Identity: the "vorbis" literal 0x012BF238 with length 6, the 8/32/8/32/32/32/32/4/4/1 field widths and OV_EFAULT (-129) are
// info.c _vorbis_pack_info exactly; ilog2 0x00C8DB60 and _v_writestring 0x00C8DB80 are info.c's statics. Catalogued as gap-scan.
// Callees: oggpack_write @ 0x00C90FC0, _v_writestring @ 0x00C8DB80, ilog2 @ 0x00C8DB60.
typedef struct {
    long endbyte;
    int endbit;
    unsigned char* buffer;
    unsigned char* ptr;
    long storage;
} oggpack_buffer;
typedef struct vorbis_info {
    int version;
    int channels;
    long rate;
    long bitrate_upper;
    long bitrate_nominal;
    long bitrate_lower;
    long bitrate_window;
    void* codec_setup;
} vorbis_info;

typedef struct codec_setup_info {      // codec_internal.h (leading members)
    long blocksizes[2];
} codec_setup_info;

extern "C" void __fastcall oggpack_write(oggpack_buffer* b, unsigned long value, int bits);   // 0x00C90FC0

extern "C" {
static __declspec(noinline) int __fastcall ilog2(unsigned int v)   // 0x00C8DB60
{
    int ret = 0;
    if (v)
        --v;
    while (v) {
        ret++;
        v >>= 1;
    }
    return (ret);
}

static __declspec(noinline) void _v_writestring(oggpack_buffer* o, const char* s, int bytes)   // 0x00C8DB80
{
    while (bytes--) {
        oggpack_write(o, *s++, 8);
    }
}

static __declspec(noinline) int _vorbis_pack_info(oggpack_buffer* opb, vorbis_info* vi)
{
    codec_setup_info* ci = (codec_setup_info*)vi->codec_setup;
    if (!ci) return (-129);   // OV_EFAULT

    /* preamble */
    oggpack_write(opb, 0x01, 8);
    _v_writestring(opb, "vorbis", 6);

    /* basic information about the stream */
    oggpack_write(opb, 0x00, 32);
    oggpack_write(opb, vi->channels, 8);
    oggpack_write(opb, vi->rate, 32);

    oggpack_write(opb, vi->bitrate_upper, 32);
    oggpack_write(opb, vi->bitrate_nominal, 32);
    oggpack_write(opb, vi->bitrate_lower, 32);

    oggpack_write(opb, ilog2(ci->blocksizes[0]), 4);
    oggpack_write(opb, ilog2(ci->blocksizes[1]), 4);
    oggpack_write(opb, 1, 1);

    return (0);
}

// Same-TU caller (the _vorbis_pack_info call of info.c vorbis_analysis_headerout), present so the static gets retail's private
// convention. Not graded.
int __cdecl _vorbis_pack_info_caller(oggpack_buffer* opb, vorbis_info* vi) { return _vorbis_pack_info(opb, vi); }
}