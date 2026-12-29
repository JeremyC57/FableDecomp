// _vorbis_unpack_comment(vorbis_comment* vc, oggpack_buffer* opb) -- libvorbis info.c: read the comment header body (vendor string, comment count, each length-prefixed comment, framing bit); vorbis_comment_clear + OV_EBADHEADER on a bad header
// Vendor-proof: libvorbis-1.0.1(lib/info.c) @_vorbis_unpack_comment@8 -- 221 bytes verified against Fable.exe 0x00C8E200
// Shape (retry1): parked as an "LTCG custom register convention" gap; inside `extern "C" { static __declspec(noinline) }` with a same-TU caller VC7.1 /O2 gives the libvorbis static retail's private register convention itself (chunk 585/586/593 lever).
// Leaf: @_vorbis_unpack_comment@8
// Flags: /Gr
// Convention: the libvorbis files of retail are /Gr objects (every function of them that has its own code is @name@N); a static keeps that name while VC7.1 passes its arguments in registers of its own choice.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C8E200, length 221 bytes (224 with padding); `ret 4`.
// Library: libpk's statically linked Xiph vorbisfile/libvorbis/libogg ("Xiph.Org libVorbis I 20030909", a post-1.0.1 CVS
// tree with crosslap and halfrate support). No PDB/RTTI: the name is the Xiph API / static-function name.
// Convention (VC7.1 private, picked for the same-TU static) -- vc in esi, opb on the stack (callee-clean); the callee _v_readstring 0x00C8DBB0 takes o in ebx, buf in ecx, bytes in eax. The _v_readstring body sits in the TU as a static so the call passes its registers.
// Reference body: the libvorbis body; oggpack_read 0x00C915A0, MSVCR71 calloc (IAT 0x01440058), vorbis_comment_clear 0x00C8DEF0.
extern "C" __declspec(dllimport) void* __cdecl calloc(unsigned int count, unsigned int size);   // IAT 0x01440058
#define FABLE_RETAIL_LIBPK_DECODER_FACTORY_PASS23
#include <stddef.h>
#include "libpk/OggVorbisNativeTypes.h"

#define OV_EBADHEADER -133
extern "C" long __fastcall oggpack_read(oggpack_buffer* b, int bits);                 // 0x00C915A0
extern "C" void __fastcall vorbis_comment_clear(vorbis_comment* vc);                  // 0x00C8DEF0

extern "C" {
static __declspec(noinline) void _v_readstring(oggpack_buffer* o, char* buf, int bytes)   // 0x00C8DBB0
{
    while (bytes--) {
        *buf++ = (char)oggpack_read(o, 8);
    }
}

static __declspec(noinline) int _vorbis_unpack_comment(vorbis_comment* vc, oggpack_buffer* opb)
{
    int i;
    int vendorlen = oggpack_read(opb, 32);
    if (vendorlen < 0) goto err_out;
    vc->vendor = (char*)calloc(vendorlen + 1, 1);
    _v_readstring(opb, vc->vendor, vendorlen);
    vc->comments = oggpack_read(opb, 32);
    if (vc->comments < 0) goto err_out;
    vc->user_comments = (char**)calloc(vc->comments + 1, sizeof(*vc->user_comments));
    vc->comment_lengths = (int*)calloc(vc->comments + 1, sizeof(*vc->comment_lengths));

    for (i = 0; i < vc->comments; i++) {
        int len = oggpack_read(opb, 32);
        if (len < 0) goto err_out;
        vc->comment_lengths[i] = len;
        vc->user_comments[i] = (char*)calloc(len + 1, 1);
        _v_readstring(opb, vc->user_comments[i], len);
    }
    if (oggpack_read(opb, 1) != 1) goto err_out; /* EOP check */

    return (0);
err_out:
    vorbis_comment_clear(vc);
    return (OV_EBADHEADER);
}

// Same-TU caller (the _vorbis_unpack_comment call of info.c vorbis_synthesis_headerin), present so the static gets retail's private
// convention. Not graded.
int __cdecl _vorbis_unpack_comment_caller(vorbis_comment* vc, oggpack_buffer* opb) { return _vorbis_unpack_comment(vc, opb); }
}