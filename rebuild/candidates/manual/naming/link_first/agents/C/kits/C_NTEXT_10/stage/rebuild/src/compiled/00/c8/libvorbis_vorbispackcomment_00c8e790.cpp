// libvorbis::_vorbis_pack_comment(oggpack_buffer* opb, vorbis_comment* vc) -- libvorbis info.c: write the comment header (type 3, "vorbis", the vendor string "Xiph.Org libVorbis I 20030909", every comment length-prefixed, framing bit)
// Vendor-proof: libvorbis-1.0.1(lib/info.c) @_vorbis_pack_comment@8 -- 230 bytes verified against Fable.exe 0x00C8E790
// Shape (retry1): parked as an "LTCG custom register arguments" gap; inside one info.c TU VC7.1 /O2 gives both statics retail's private conventions itself: _vorbis_pack_comment (opb in ecx, vc on the stack, `ret 4`) and the earlier-defined _v_writestring static (o in ebx, s in ecx, bytes in eax) (chunk 585/586/593 lever).
// Leaf: @_vorbis_pack_comment@8
// Flags: /Gr /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C8E790, length 230 bytes (240 with padding); `ret 4`; /GS.
// Library: libpk's statically linked Xiph vorbisfile/libvorbis/libogg ("Xiph.Org libVorbis I 20030909", a post-1.0.1 CVS
// tree with crosslap and halfrate support). No PDB/RTTI: the name is the Xiph API / static-function name.
// Convention: info.c static (opb in ecx, vc on the stack, callee-clean); /GS cookie (0x0139C8A8, __security_check_cookie 0x00BFE9F9) for the vendor char array; its callee _v_writestring 0x00C8DB80 is the info.c static with the private convention (o in ebx, s in ecx, bytes in eax).
// Reference body: the libvorbis body (vendor template @ 0x012BF240, "vorbis" @ 0x012BF238); oggpack_write 0x00C90FC0 (__fastcall).
#include <string.h>
extern "C" __declspec(dllimport) void* __cdecl malloc(unsigned int size);                       // IAT 0x01440158
#define FABLE_RETAIL_LIBPK_DECODER_FACTORY_PASS23
#include <stddef.h>
#include "libpk/OggVorbisNativeTypes.h"

struct ogg_packet {                     // 0x20 bytes
    unsigned char* packet;              // +0x00
    long           bytes;               // +0x04
    long           b_o_s;               // +0x08
    long           e_o_s;               // +0x0c
    ogg_int64_t    granulepos;          // +0x10
    ogg_int64_t    packetno;            // +0x18
};

#define OV_EIMPL  -130
extern "C" void __fastcall oggpack_write(oggpack_buffer* b, unsigned long value, int bits);   // 0x00C90FC0

extern "C" {
// 0x00C8DB80 _v_writestring: the landed info.c static (retry1 00c8db80), defined first so VC7.1 gives it the private convention.
static __declspec(noinline) void _v_writestring(oggpack_buffer* o, char* s, int bytes)
{
    while (bytes--) {
        oggpack_write(o, *s++, 8);
    }
}

static __declspec(noinline) int _vorbis_pack_comment(oggpack_buffer* opb, vorbis_comment* vc)
{
    char temp[] = "Xiph.Org libVorbis I 20030909";
    int bytes = strlen(temp);

    /* preamble */
    oggpack_write(opb, 0x03, 8);
    _v_writestring(opb, "vorbis", 6);

    /* vendor */
    oggpack_write(opb, bytes, 32);
    _v_writestring(opb, temp, bytes);

    /* comments */
    oggpack_write(opb, vc->comments, 32);
    if (vc->comments) {
        int i;
        for (i = 0; i < vc->comments; i++) {
            if (vc->user_comments[i]) {
                oggpack_write(opb, vc->comment_lengths[i], 32);
                _v_writestring(opb, vc->user_comments[i], vc->comment_lengths[i]);
            } else {
                oggpack_write(opb, 0, 32);
            }
        }
    }
    oggpack_write(opb, 1, 1);

    return (0);
}

// 0x00C8EA70 vorbis_commentheader_out(vorbis_comment* vc, ogg_packet* op): info.c, the caller that gives the static above retail's private convention.
void __fastcall oggpack_writeinit(oggpack_buffer* b);   // 0x00C90F10
long __fastcall oggpack_bytes(oggpack_buffer* b);       // 0x00C917B0
int __fastcall vorbis_commentheader_out(vorbis_comment* vc, ogg_packet* op)
{
    oggpack_buffer opb;

    oggpack_writeinit(&opb);
    if (_vorbis_pack_comment(&opb, vc)) return OV_EIMPL;

    op->packet = (unsigned char*)malloc(oggpack_bytes(&opb));
    memcpy(op->packet, opb.buffer, oggpack_bytes(&opb));

    op->bytes = oggpack_bytes(&opb);
    op->b_o_s = 0;
    op->e_o_s = 0;
    op->granulepos = 0;

    return 0;
}
}
