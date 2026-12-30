// COggVorbisStream::~COggVorbisStream() -- EH-framed destructor of libpk's Ogg Vorbis audio stream: its vtable (0x012BF1C4), ov_clear on the OggVorbis_File (+0x80) when the file was opened (+0x78; EH state 1), the PKCBufferedReader member (+4, ~PKCBufferedReader 0x00C4B270; state 0), then the inline IAudioStream destructor (vtable 0x012BEFFC)
// Leaf: ??1COggVorbisStream@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C885C0, 96 bytes, thiscall, plain `ret`.
// Identity (sweep1, 2026-10-25; FINDINGS chunk 445 "0xC885C0 ~CAInputProcess is ~COggVorbisStream (+0x78 opened flag,
//   +0x80 is the OggVorbis_File + ov_clear 0xC8A7E0, +4 is the 0x70-byte CStreamReader, +0x74 valid flag)"):
//   - its only caller is the scalar deleting destructor 0x00C88870, slot 0 of 0x012BF1C4, the vtable agent445's landed
//     COggVorbisStream::COggVorbisStream 0x00C88780 stores (slots 1-5: GetLength 0x00C88620 .. GetState 0x00C88770);
//   - the constructor builds the same members: the reader (source, segment) 0x00C4B300 at +4 (its destructor 0x00C4B270
//     is EH state 1 there), sets the opened flag +0x78 and opens +0x80 with ov_open 0x00C8CAE0; the reader is libpk's
//     PKCBufferedReader (its constructor's and seek's messages name `.\PKCBufferedReader.cpp`; agent445's CStreamReader);
//   - 0x00C8A7E0 is the landed libvorbis 1.0.1 ov_clear (block/dsp/stream clear, every link's info and comment freed).
//   The landed CAInputProcess name is a propagated manifest label; descriptive names (libpk: no PDB/RTTI).
// Shape: ov_clear is declared with C++ linkage, as in the constructor's TU: under /EHsc an extern "C" callee is nothrow
//   and the state-1 store before the test disappears.
#define FABLE_RETAIL_LIBPK_DECODER_FACTORY_PASS23
#include "libpk/IAudioStream.h"

extern "C" int __fastcall ov_clear(OggVorbis_File* vf) throw(...);    // 0x00C8A7E0

COggVorbisStream::~COggVorbisStream()
{
    if (m_opened)
        ov_clear(&m_vf);
}
