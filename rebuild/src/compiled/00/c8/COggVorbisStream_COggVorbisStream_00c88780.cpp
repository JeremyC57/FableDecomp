// COggVorbisStream::COggVorbisStream(void* source, const PKCBufferedReaderParams& segment) -- build the stream reader over the source segment, open it as an Ogg Vorbis file, and mark the stream valid only when it is seekable and every logical link is stereo
// Flags: /EHsc
// Leaf: ??0COggVorbisStream@@QAE@PAXABUPKCBufferedReaderParams@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C88780, length 237 bytes (+ int3 padding), ret 8. EH frame (handler
//   0x01216870, unwind map 0x01370EA0: state 0 = the interface base, state 1 = the reader member).
// Callees: PKCBufferedReader ctor 0x00C4B300 (dtor 0x00C4B270), libpk's vorbisfile ov_open_callbacks 0x00C8CAE0, ov_seekable
//   0x00C8A950, ov_comment 0x00C8BAE0, ov_info 0x00C8BAB0 (all __fastcall).
// Layout (descriptive; libpk Ogg decoder, no PDB/RTTI): vtable 0x012BF1C4 (deleting dtor 0x00C88870, then GetLength
//   0x00C88620 = ov_pcm_total(-1), Seek 0x00C88640, Read 0x00C886B0, GetRate 0x00C88740, GetState 0x00C88770);
//   interface base vtable 0x012BEFFC (inline dtor 0x00C88890). Reader +4 (vtable 0x012B8458, 0x70 bytes), valid
//   flag +0x74, opened flag +0x78 (the dtor 0x00C885C0 calls ov_clear when set), OggVorbis_File +0x80 (0x2C0 bytes).
// Fix (sweep1, 2026-10-25): the reader class is libpk's PKCBufferedReader (the file name its constructor 0x00C4B300 and
//   seek 0x00C4AA40 log), not a descriptive CStreamReader; its destructor 0x00C4B270 is renamed to match.
// Shape: the vorbisfile entry points have C linkage and are declared throw(...): without it /EHsc takes them for functions
//   that do not throw and drops the state-1 store before ov_open_callbacks. `vc` / `vi` are named locals (the header info read is otherwise unused)
//   and the comment walk is an empty `for`: this is what gives retail's ebp (reader, then comment cursor, then link
//   index) / edi (file) assignment; the one-expression spelling swaps the two registers.
#define FABLE_RETAIL_LIBPK_DECODER_FACTORY_PASS23
#include "libpk/IAudioStream.h"

// libpk's vorbisfile. throw(...): a function with C linkage counts as one that does not throw under /EHsc.
extern "C" int __fastcall ov_open_callbacks(void* datasource, OggVorbis_File* vf, char* initial, long ibytes) throw(...);   // 0x00C8CAE0
extern "C" long __fastcall ov_seekable(OggVorbis_File* vf) throw(...);                      // 0x00C8A950
extern "C" vorbis_comment* __fastcall ov_comment(OggVorbis_File* vf, int link) throw(...);  // 0x00C8BAE0
extern "C" vorbis_info* __fastcall ov_info(OggVorbis_File* vf, int link) throw(...);        // 0x00C8BAB0

COggVorbisStream::COggVorbisStream(void* source, const PKCBufferedReaderParams& segment)
    : m_reader(source, segment)
{
    m_valid = 0;
    m_opened = 1;
    if (ov_open_callbacks(&m_reader, &m_vf, 0, 0) < 0)
        return;
    m_opened = 1;
    if (!ov_seekable(&m_vf))
        return;
    vorbis_comment* vc = ov_comment(&m_vf, -1);
    char** comment = vc->user_comments;
    vorbis_info* vi = ov_info(&m_vf, -1);
    for (; *comment; ++comment) {
    }
    int i;
    for (i = 0; i < m_vf.links; i++) {
        vi = ov_info(&m_vf, i);
        if (vi->channels != 2)
            return;
    }
    m_valid = 1;
}
