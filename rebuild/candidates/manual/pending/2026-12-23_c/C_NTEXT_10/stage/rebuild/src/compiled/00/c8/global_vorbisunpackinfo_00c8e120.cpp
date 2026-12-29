// _vorbis_unpack_info(vorbis_info* vi, oggpack_buffer* opb) -- libvorbis info.c: read the identification header body (version, channels, rate, three bitrates, the two block sizes, framing bit) and validate it
// Vendor-proof: libvorbis-1.0.1(lib/info.c) @_vorbis_unpack_info@8 -- 220 bytes verified against Fable.exe 0x00C8E120
// Shape (retry1): parked as an "LTCG custom register convention" gap; inside `extern "C" { static __declspec(noinline) }` with a same-TU caller VC7.1 /O2 gives the libvorbis static retail's private register convention itself (chunk 585/586/593 lever).
// Leaf: @_vorbis_unpack_info@8
// Flags: /Gr
// Convention: the libvorbis files of retail are /Gr objects (every function of them that has its own code is @name@N); a static keeps that name while VC7.1 passes its arguments in registers of its own choice.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C8E120, length 220 bytes (224 with padding).
// Library: libpk's statically linked Xiph vorbisfile/libvorbis/libogg ("Xiph.Org libVorbis I 20030909", a post-1.0.1 CVS
// tree with crosslap and halfrate support). No PDB/RTTI: the name is the Xiph API / static-function name.
// Convention (VC7.1 private, picked for the same-TU static) -- vi in edi, opb in esi, both unsaved.
// Reference body: the libvorbis body; oggpack_read 0x00C915A0 (__fastcall), vorbis_info_clear 0x00C8DFB0 (__fastcall vi in ecx). OV_EFAULT -129, OV_EVERSION -134, OV_EBADHEADER -133.
#define FABLE_RETAIL_LIBPK_DECODER_FACTORY_PASS23
#include <stddef.h>
#include "libpk/OggVorbisNativeTypes.h"
// The first members of codec_setup_info (libvorbis 1.0.1 codec_internal.h); the whole record stands in engine/Vorbis.h, which only a C file can read.
struct codec_setup_info { long blocksizes[2]; };

#define OV_EBADHEADER -133
#define OV_EVERSION   -134
extern "C" long __fastcall oggpack_read(oggpack_buffer* b, int bits);   // 0x00C915A0
extern "C" void __fastcall vorbis_info_clear(vorbis_info* vi);          // 0x00C8DFB0

extern "C" {
static __declspec(noinline) int _vorbis_unpack_info(vorbis_info* vi, oggpack_buffer* opb)
{
    codec_setup_info* ci = (codec_setup_info*)vi->codec_setup;
    if (!ci) return (-129);

    vi->version = oggpack_read(opb, 32);
    if (vi->version != 0) return (OV_EVERSION);

    vi->channels = oggpack_read(opb, 8);
    vi->rate = oggpack_read(opb, 32);

    vi->bitrate_upper = oggpack_read(opb, 32);
    vi->bitrate_nominal = oggpack_read(opb, 32);
    vi->bitrate_lower = oggpack_read(opb, 32);

    ci->blocksizes[0] = 1 << oggpack_read(opb, 4);
    ci->blocksizes[1] = 1 << oggpack_read(opb, 4);

    if (vi->rate < 1) goto err_out;
    if (vi->channels < 1) goto err_out;
    if (ci->blocksizes[0] < 8) goto err_out;
    if (ci->blocksizes[1] < ci->blocksizes[0]) goto err_out;

    if (oggpack_read(opb, 1) != 1) goto err_out; /* EOP check */

    return (0);
err_out:
    vorbis_info_clear(vi);
    return (OV_EBADHEADER);
}

// Same-TU caller (the _vorbis_unpack_info call of info.c vorbis_synthesis_headerin), present so the static gets retail's private
// convention. Not graded.
int __cdecl _vorbis_unpack_info_caller(vorbis_info* vi, oggpack_buffer* opb) { return _vorbis_unpack_info(vi, opb); }
}