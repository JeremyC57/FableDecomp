// _v_readstring(oggpack_buffer* o, char* buf, int bytes) -- libvorbis info.c: read `bytes` 8-bit characters from the bit packer into buf
// Vendor-proof: libvorbis-1.0.1(lib/info.c) @_v_readstring@12 -- 37 bytes verified against Fable.exe 0x00C8DBB0
// Shape (retry1): parked as an "LTCG custom register convention" gap; inside `extern "C" { static __declspec(noinline) }` with a same-TU caller VC7.1 /O2 gives the libvorbis static retail's private register convention itself (chunk 585/586/593 lever).
// Leaf: @_v_readstring@12
// Flags: /Gr
// Convention: the libvorbis files of retail are /Gr objects (every function of them that has its own code is @name@N); a static keeps that name while VC7.1 passes its arguments in registers of its own choice.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C8DBB0, length 37 bytes (48 with padding).
// Library: libpk's statically linked Xiph vorbisfile/libvorbis/libogg ("Xiph.Org libVorbis I 20030909", a post-1.0.1 CVS
// tree with crosslap and halfrate support). No PDB/RTTI: the name is the Xiph API / static-function name.
// Convention (VC7.1 private, picked for the same-TU static) -- o in ebx, buf in ecx, bytes in eax.
// Reference body: the libvorbis while(bytes--) loop; oggpack_read 0x00C915A0 (__fastcall b, bits).
#define FABLE_RETAIL_LIBPK_DECODER_FACTORY_PASS23
#include <stddef.h>
#include "libpk/OggVorbisNativeTypes.h"

extern "C" long __fastcall oggpack_read(oggpack_buffer* b, int bits);   // 0x00C915A0

extern "C" {
static __declspec(noinline) void _v_readstring(oggpack_buffer* o, char* buf, int bytes)
{
    while (bytes--) {
        *buf++ = (char)oggpack_read(o, 8);
    }
}

// Same-TU caller (the _v_readstring calls of info.c _vorbis_unpack_comment), present so the static gets retail's private
// convention. Not graded.
void __cdecl _v_readstring_caller(oggpack_buffer* o, char* buf, int bytes) { _v_readstring(o, buf, bytes); }
}