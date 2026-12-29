// libvorbis::_v_writestring(oggpack_buffer* o, char* s, int bytes) -- libvorbis info.c: write `bytes` characters of s into the bit packer, 8 bits each
// Vendor-proof: libvorbis-1.0.1(lib/info.c) @_v_writestring@12 -- 35 bytes verified against Fable.exe 0x00C8DB80
// Shape (retry1): parked as an "LTCG custom register convention" gap; inside `extern "C" { static __declspec(noinline) }` with a same-TU caller VC7.1 /O2 gives the libvorbis static retail's private register convention itself (chunk 585/586/593 lever).
// Leaf: @_v_writestring@12
// Flags: /Gr
// Convention: the libvorbis files of retail are /Gr objects (every function of them that has its own code is @name@N); a static keeps that name while VC7.1 passes its arguments in registers of its own choice.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C8DB80, length 35 bytes (48 with padding).
// Library: libpk's statically linked Xiph vorbisfile/libvorbis/libogg ("Xiph.Org libVorbis I 20030909", a post-1.0.1 CVS
// tree with crosslap and halfrate support). No PDB/RTTI: the name is the Xiph API / static-function name.
// Convention (VC7.1 private, picked for the same-TU static) -- o in ebx (kept across, never saved), s in ecx, bytes in eax.
// Reference body: the libvorbis while(bytes--) loop; oggpack_write 0x00C90FC0 (__fastcall b, value, bits on the stack).
#define FABLE_RETAIL_LIBPK_DECODER_FACTORY_PASS23
#include <stddef.h>
#include "libpk/OggVorbisNativeTypes.h"

extern "C" void __fastcall oggpack_write(oggpack_buffer* b, unsigned long value, int bits);   // 0x00C90FC0

extern "C" {
static __declspec(noinline) void _v_writestring(oggpack_buffer* o, char* s, int bytes)
{
    while (bytes--) {
        oggpack_write(o, *s++, 8);
    }
}

// Same-TU caller (the _v_writestring calls of info.c _vorbis_pack_info / _vorbis_pack_comment), present so the static gets retail's private
// convention. Not graded.
void __cdecl _v_writestring_caller(oggpack_buffer* o, char* s, int bytes) { _v_writestring(o, s, bytes); }
}