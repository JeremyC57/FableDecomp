// libvorbis::ov_read(OggVorbis_File* vf, char* buffer, int length, int bigendianp, int word, int sgned, int* bitstream) -- vorbisfile.c: the PCM decode entry point -- OV_EINVAL before the file is open; pull decoded samples (vorbis_synthesis_pcmout), fetching and decoding packets (_fetch_and_process_packet) until some are available (0 at end of stream, a negative error passed through); then pack as many whole frames as fit in `length` bytes as 8-bit (signed or offset 128) or 16-bit (host-order signed / unsigned, or byte-swapped big / little endian) samples through vorbis_ftoi with clipping, tell the decoder they were consumed, advance pcm_offset, report the current link and return the byte count
// Leaf: @ov_read@28
// Retail-asm: 0x00C89BE1 `fld qword ptr [esp+8]` + 0x00C89BE5 `fistp dword ptr [esp]` -- os.h vorbis_ftoi, whose body this TU defines through VORBIS_FTOI so c2 sees its eax-only clobber set at ov_read's five calls (0x00C89BE0); VC7.1 C++ `(long)f` calls _ftol2 and /QIfist emits `fistp qword`, so the bare dword fistp is the original's inline asm.
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C8BB20, 950 bytes (`ret 14h` at 0x00C8BED3), LTCG `extern "C" __fastcall` (vf in ecx, buffer in
//   edx, five more on the stack), ebp frame with `and esp,-8`. Callees: host_is_big_endian 0x00C8BB10 (landed), vorbis_synthesis_pcmout
//   0x00C908E0, _fetch_and_process_packet 0x00C8A540 (vorbisfile.c static: vf in eax, `ret 0Ch`), ov_info 0x00C8BAB0,
//   vorbis_synthesis_read 0x00C90930, vorbis_ftoi 0x00C89BE0 (os.h's MSVC `fld f ; fistp i` helper, the double pushed, callee-pop
//   `ret 8`; libpk's os.h leaves vorbis_fpu_setround / restore empty: no fnstcw/fldcw in the body). Caller: COggVorbisStream::Read
//   0x00C886B0 (landed, `ov_read(&m_vf, out, remaining, 0, 2, 1, &bitstream)`).
// Unit (kit C_VORBIS_1): this file is the one unit of lib/vorbisfile.c for 44 rows (kits C_VORBIS_1 and C_VORBIS_2): every function of the file that
//   has a row stands here, and all of them are equal to Fable.exe. /GS is the flag of the whole file: ov_raw_seek reads the cookie at 0x00C8AB76.
// Extent note: the catalogued 1132-byte extent 0x00C8BB20 holds TWO functions: ov_read (950 bytes) and, after the int3 pad,
//   vorbisfile.c's ov_read_float 0x00C8BEE0 (172 bytes, `ret 8`), the next function in file order (then _ov_splice 0x00C8BF90, landed).
//   Both are in this TU; graded against the split extents (trim_oracle.tsv); the chunk oracle's row needs splitting at landing.
// Identity (two sources): (1) the body is Xiph libvorbis 1.0.1 lib/vorbisfile.c ov_read verbatim: the INITSET pcmout loop, OV_EOF -> 0,
//   `samples > length/bytespersample` clamp, the 128.f / 32768.f scales with the 127/-128 and 32767/-32768 clips, the four 16-bit
//   packing arms (host order channel-major, big-endian and little-endian byte pairs), then vorbis_synthesis_read / pcm_offset /
//   current_link; (2) the landed COggVorbisStream::Read binds `@ov_read@28` here, and vorbisfile.c order puts it right after
//   host_is_big_endian 0x00C8BB10 (its first call). The catalog name "Primitive_ProcessVertexBuffer" is a propagated guess.
// Shape: the landed vorbisfile.c slice TU (libvorbis_ovpcmseek_00c8b490.cpp: every static as a same-TU `static __declspec(noinline)`
//   body with its real convention, /GS for ov_raw_seek's array) with ov_read and ov_read_float appended; only
//   `@ov_read@28` is this row. Devices (both needed, 1004 -> 936 -> 950 -> match): (a) vorbis_ftoi 0x00C89BE0 is given its body in
//   this TU through the shared ASM_RULES header libvorbis/vorbis_ftoi.h (VORBIS_FTOI: the os.h `fld f ; fistp i` block on the
//   retail path, fable_portable::vorbis_ftoi under FABLE_PORTABLE; the landed 0x00CA4570 lsp.c TU does the same), because
//   LTCG let the retail allocator see that the helper clobbers only eax: with it in the TU VC7.1 /O2 keeps the packing loops'
//   `i` in edx and `off` in ebx across the call as retail does, with a mere declaration both spill; (b) `int val=0;` in place
//   of Xiph's `int val;` in the packing block: the initialised declaration numbers `val` before `off`, so the 8-bit arm's
//   `*buffer++=val+off` adds into val's register (`add al,bl ; mov [esi],al`, retail) instead of copying off into cl first
//   (`mov cl,bl ; add cl,al`, +2 bytes and a shorter loop-head pad); the dead store is folded away, no other byte moves.
#include "libvorbis/vorbis_ftoi.h"
// ---- libogg 1.1 / libvorbis 1.0.1 (20030909) public structures, as statically linked into libpk ----
#include <string.h>
extern "C" __declspec(dllimport) void* __cdecl realloc(void* block, unsigned int size);   // IAT 0x01440054
extern "C" __declspec(dllimport) void* __cdecl malloc(unsigned int size);   // IAT 0x01440158
extern "C" __declspec(dllimport) void* __cdecl calloc(unsigned int count, unsigned int size);   // IAT 0x01440058
typedef __int64 ogg_int64_t;

typedef struct {
    long endbyte;
    int endbit;
    unsigned char* buffer;
    unsigned char* ptr;
    long storage;
} oggpack_buffer;

typedef struct {
    unsigned char* data;
    int storage;
    int fill;
    int returned;
    int unsynced;
    int headerbytes;
    int bodybytes;
} ogg_sync_state;

typedef struct {
    unsigned char* body_data;
    long body_storage;
    long body_fill;
    long body_returned;
    int* lacing_vals;
    ogg_int64_t* granule_vals;
    long lacing_storage;
    long lacing_fill;
    long lacing_packet;
    long lacing_returned;
    unsigned char header[282];
    int header_fill;
    int e_o_s;
    int b_o_s;
    long serialno;
    long pageno;
    ogg_int64_t packetno;
    ogg_int64_t granulepos;
} ogg_stream_state;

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

typedef struct vorbis_comment {
    char** user_comments;
    int* comment_lengths;
    int comments;
    char* vendor;
} vorbis_comment;

typedef struct vorbis_dsp_state {
    int analysisp;
    vorbis_info* vi;
    float** pcm;
    float** pcmret;
    int pcm_storage;
    int pcm_current;
    int pcm_returned;
    int preextrapolate;
    int eofflag;
    long lW;
    long W;
    long nW;
    long centerW;
    ogg_int64_t granulepos;
    ogg_int64_t sequence;
    ogg_int64_t glue_bits;
    ogg_int64_t time_bits;
    ogg_int64_t floor_bits;
    ogg_int64_t res_bits;
    void* backend_state;
} vorbis_dsp_state;

typedef struct vorbis_block {
    float** pcm;
    oggpack_buffer opb;
    long lW;
    long W;
    long nW;
    int pcmend;
    int mode;
    int eofflag;
    ogg_int64_t granulepos;
    ogg_int64_t sequence;
    vorbis_dsp_state* vd;
    void* localstore;
    long localtop;
    long localalloc;
    long totaluse;
    struct alloc_chain* reap;
    long glue_bits;
    long time_bits;
    long floor_bits;
    long res_bits;
    void* internal;
} vorbis_block;

// libpk's private vorbisfile: no ov_callbacks member (reads go through the owner's stream reader), 0x2C0 bytes.
typedef struct OggVorbis_File {
    void* datasource;                      // +0x000
    int seekable;                          // +0x004
    ogg_int64_t offset;                    // +0x008
    ogg_int64_t end;                       // +0x010
    ogg_sync_state oy;                     // +0x018
    int links;                             // +0x034
    ogg_int64_t* offsets;                  // +0x038
    ogg_int64_t* dataoffsets;              // +0x03c
    long* serialnos;                       // +0x040
    ogg_int64_t* pcmlengths;               // +0x044
    vorbis_info* vi;                       // +0x048
    vorbis_comment* vc;                    // +0x04c
    ogg_int64_t pcm_offset;                // +0x050
    int ready_state;                       // +0x058
    long current_serialno;                 // +0x05c
    int current_link;                      // +0x060
    double bittrack;                       // +0x068
    double samptrack;                      // +0x070
    ogg_stream_state os;                   // +0x078
    vorbis_dsp_state vd;                   // +0x1e0
    vorbis_block vb;                       // +0x250
} OggVorbis_File;
typedef struct ogg_page {
    unsigned char* header;
    long header_len;
    unsigned char* body;
    long body_len;
} ogg_page;
// libpk's stream reader, the OggVorbis_File datasource: Tell 0x00C4AA20, GetSize 0x00C4AA30, Seek 0x00C4AFD0, ReadBlock 0x00C4B890.
#define FABLE_RETAIL_PKCBUFFEREDREADER_POLL_PASS23
#define FABLE_RETAIL_PKCBUFFEREDREADER_GETSIZE_SEEK
#define FABLE_RETAIL_PKCBUFFEREDREADER_READBLOCK
#define FABLE_RETAIL_PKCBUFFEREDREADER_STREAM
#include "/tmp/claude-0/s/849410746575/scratchpad/lanes/ED2/n1/w/V4/hdr/PKCBufferedReader_t.h"
extern "C" {
char* __fastcall ogg_sync_buffer(ogg_sync_state* oy, long size);       // 0x00C8D470
int __fastcall ogg_sync_wrote(ogg_sync_state* oy, long bytes);         // 0x00C8D4F0
int __fastcall ogg_sync_reset(ogg_sync_state* oy);                     // 0x00C8D950
long __fastcall ogg_sync_pageseek(ogg_sync_state* oy, ogg_page* og);   // 0x00C8D510
}
extern "C" __declspec(dllimport) int* __cdecl _errno(void);   // IAT 0x01440008 (msvcr71 errno)
#define errno (*_errno())
#define CHUNKSIZE 8500
#ifndef NULL
#define NULL 0
#endif
#define OV_FALSE  -1
#define OV_EOF    -2
#define OV_EREAD  -128
#define OV_EFAULT -129

extern "C" {

#pragma auto_inline(off)
static __declspec(noinline) long _get_data(OggVorbis_File* vf)                   // 0x00C89C10 (static)
{
    errno = 0;
    if (vf->datasource) {
        char* buffer = ogg_sync_buffer(&vf->oy, CHUNKSIZE);
        unsigned long bytes = ((PKCBufferedReader*)vf->datasource)->Tell();
        unsigned long left = ((PKCBufferedReader*)vf->datasource)->GetSize() - bytes;
        bytes = CHUNKSIZE;
        if (left < CHUNKSIZE) {
            bytes = left;
            if (bytes == 0)
                return 0;
        }
        if (!((PKCBufferedReader*)vf->datasource)->ReadBlock(buffer, bytes))
            return -1;
        ogg_sync_wrote(&vf->oy, bytes);
        return bytes;
    }
    return 0;
}

static __declspec(noinline) void __stdcall _seek_helper(OggVorbis_File* vf, ogg_int64_t offset)   // 0x00C89C80 (static)
{
    if (vf->datasource) {
        ((PKCBufferedReader*)vf->datasource)->Seek((long)offset, SEEK_ORIGIN_START);
        vf->offset = offset;
        ogg_sync_reset(&vf->oy);
    }
}

static __declspec(noinline) ogg_int64_t __stdcall _get_next_page(OggVorbis_File* vf, ogg_page* og, ogg_int64_t boundary)
{                                                                                           // 0x00C89CB0 (static)
    if (boundary > 0) boundary += vf->offset;
    while (1) {
        long more;

        if (boundary > 0 && vf->offset >= boundary) return (OV_FALSE);
        more = ogg_sync_pageseek(&vf->oy, og);

        if (more < 0) {
            vf->offset -= more;
        } else {
            if (more == 0) {
                if (!boundary) return (OV_FALSE);
                {
                    long ret = _get_data(vf);
                    if (ret == 0) return (OV_EOF);
                    if (ret < 0) return (OV_EREAD);
                }
            } else {
                ogg_int64_t ret = vf->offset;
                vf->offset += more;
                return (ret);
            }
        }
    }
}

static __declspec(noinline) ogg_int64_t __stdcall _get_prev_page(OggVorbis_File* vf, ogg_page* og)
{
    ogg_int64_t begin = vf->offset;
    ogg_int64_t end = begin;
    ogg_int64_t ret;
    ogg_int64_t offset = -1;

    while (offset == -1) {
        begin -= CHUNKSIZE;
        if (begin < 0)
            begin = 0;
        _seek_helper(vf, begin);
        while (vf->offset < end) {
            ret = _get_next_page(vf, og, end - vf->offset);
            if (ret == OV_EREAD) return (OV_EREAD);
            if (ret < 0) {
                break;
            } else {
                offset = ret;
            }
        }
    }

    /* we have the offset.  Actually snork and hold the page now */
    _seek_helper(vf, offset);
    ret = _get_next_page(vf, og, CHUNKSIZE);
    if (ret < 0)
        /* this shouldn't be possible */
        return (OV_EFAULT);

    return (offset);
}

int __fastcall ogg_page_serialno(ogg_page* og);                                       // 0x00C8CDC0

static __declspec(noinline) int __fastcall _bisect_forward_serialno(OggVorbis_File* vf, ogg_int64_t begin,
                                                                   ogg_int64_t searched, ogg_int64_t end,
                                                                   long currentno, long m)   // 0x00C89E80 (static)
{
    ogg_int64_t endsearched = end;
    ogg_int64_t next = end;
    ogg_page og;
    ogg_int64_t ret;

    /* the below guards against garbage seperating the last and
       first pages of two links. */
    while (searched < endsearched) {
        ogg_int64_t bisect;

        if (endsearched - searched < CHUNKSIZE) {
            bisect = searched;
        } else {
            bisect = (searched + endsearched) / 2;
        }

        _seek_helper(vf, bisect);
        ret = _get_next_page(vf, &og, -1);
        if (ret == OV_EREAD) return (OV_EREAD);
        if (ret < 0 || ogg_page_serialno(&og) != currentno) {
            endsearched = bisect;
            if (ret >= 0) next = ret;
        } else {
            searched = ret + og.header_len + og.body_len;
        }
    }

    _seek_helper(vf, next);
    ret = _get_next_page(vf, &og, -1);
    if (ret == OV_EREAD) return (OV_EREAD);

    if (searched >= end || ret < 0) {
        vf->links = m + 1;
        vf->offsets = (ogg_int64_t*)malloc((vf->links + 1) * sizeof(*vf->offsets));
        vf->serialnos = (long*)malloc(vf->links * sizeof(*vf->serialnos));
        vf->offsets[m + 1] = searched;
    } else {
        ret = _bisect_forward_serialno(vf, next, vf->offset,
                                       end, ogg_page_serialno(&og), m + 1);
        if (ret == OV_EREAD) return (OV_EREAD);
    }

    vf->offsets[m] = begin;
    vf->serialnos[m] = currentno;
    return (0);
}
#define OV_ENOTVORBIS -132
#define OV_EBADHEADER -133
#define OPENED     2
#define STREAMSET  3

typedef struct {
    unsigned char* packet;
    long bytes;
    long b_o_s;
    long e_o_s;
    ogg_int64_t granulepos;
    ogg_int64_t packetno;
} ogg_packet;

int __fastcall ogg_stream_reset_serialno(ogg_stream_state* os, int serialno);         // 0x00C8D9C0
void __fastcall vorbis_info_init(vorbis_info* vi);                                    // 0x00C8DF70
void __fastcall vorbis_comment_init(vorbis_comment* vc);                              // 0x00C8DBE0
int __fastcall ogg_stream_pagein(ogg_stream_state* os, ogg_page* og);                 // 0x00C8D690
int __fastcall ogg_stream_packetout(ogg_stream_state* os, ogg_packet* op);            // 0x00C8DB10
int __fastcall vorbis_synthesis_headerin(vorbis_info* vi, vorbis_comment* vc, ogg_packet* op);   // 0x00C8E580
void __fastcall vorbis_info_clear(vorbis_info* vi);                                   // 0x00C8DFB0
void __fastcall vorbis_comment_clear(vorbis_comment* vc);                             // 0x00C8DEF0

static __declspec(noinline) int __stdcall _fetch_headers(OggVorbis_File* vf, vorbis_info* vi, vorbis_comment* vc,
                                                         long* serialno, ogg_page* og_ptr)
{
    ogg_page og;
    ogg_packet op;
    int i, ret;

    if (!og_ptr) {
        ogg_int64_t llret = _get_next_page(vf, &og, CHUNKSIZE);
        if (llret == OV_EREAD) return (OV_EREAD);
        if (llret < 0) return OV_ENOTVORBIS;
        og_ptr = &og;
    }

    ogg_stream_reset_serialno(&vf->os, ogg_page_serialno(og_ptr));
    if (serialno) *serialno = vf->os.serialno;
    vf->ready_state = STREAMSET;

    /* extract the initial header from the first page and verify that the
       Ogg bitstream is in fact Vorbis data */

    vorbis_info_init(vi);
    vorbis_comment_init(vc);

    i = 0;
    while (i < 3) {
        ogg_stream_pagein(&vf->os, og_ptr);
        while (i < 3) {
            int result = ogg_stream_packetout(&vf->os, &op);
            if (result == 0) break;
            if (result == -1) {
                ret = OV_EBADHEADER;
                goto bail_header;
            }
            if ((ret = vorbis_synthesis_headerin(vi, vc, &op))) {
                goto bail_header;
            }
            i++;
        }
        if (i < 3)
            if (_get_next_page(vf, og_ptr, CHUNKSIZE) < 0) {
                ret = OV_EBADHEADER;
                goto bail_header;
            }
    }
    return 0;

bail_header:
    vorbis_info_clear(vi);
    vorbis_comment_clear(vc);
    vf->ready_state = OPENED;

    return ret;
}

ogg_int64_t __fastcall ogg_page_granulepos(ogg_page* og);                             // 0x00C8CD30
long __fastcall vorbis_packet_blocksize(vorbis_info* vi, ogg_packet* op);             // 0x00C8EFC0

static __declspec(noinline) void __stdcall _prefetch_all_headers(OggVorbis_File* vf, ogg_int64_t dataoffset)
{                                                                                           // 0x00C8A1D0 (static)
    ogg_page og;
    int i;
    ogg_int64_t ret;

    vf->vi = (vorbis_info*)realloc(vf->vi, vf->links * sizeof(*vf->vi));
    vf->vc = (vorbis_comment*)realloc(vf->vc, vf->links * sizeof(*vf->vc));
    vf->dataoffsets = (ogg_int64_t*)malloc(vf->links * sizeof(*vf->dataoffsets));
    vf->pcmlengths = (ogg_int64_t*)malloc(vf->links * 2 * sizeof(*vf->pcmlengths));

    for (i = 0; i < vf->links; i++) {
        if (i == 0) {
            /* we already grabbed the initial header earlier.  Just set the offset */
            vf->dataoffsets[i] = dataoffset;
            _seek_helper(vf, dataoffset);

        } else {

            /* seek to the location of the initial header */

            _seek_helper(vf, vf->offsets[i]);
            if (_fetch_headers(vf, vf->vi + i, vf->vc + i, NULL, NULL) < 0) {
                vf->dataoffsets[i] = -1;
            } else {
                vf->dataoffsets[i] = vf->offset;
            }
        }

        /* fetch beginning PCM offset */

        if (vf->dataoffsets[i] != -1) {
            ogg_int64_t accumulated = 0;
            long lastblock = -1;
            int result;

            ogg_stream_reset_serialno(&vf->os, vf->serialnos[i]);

            while (1) {
                ogg_packet op;

                ret = _get_next_page(vf, &og, -1);
                if (ret < 0)
                    /* this should not be possible unless the file is
                       truncated/mangled */
                    break;

                if (ogg_page_serialno(&og) != vf->serialnos[i])
                    break;

                /* count blocksizes of all frames in the page */
                ogg_stream_pagein(&vf->os, &og);
                while ((result = ogg_stream_packetout(&vf->os, &op))) {
                    if (result > 0) { /* ignore holes */
                        long thisblock = vorbis_packet_blocksize(vf->vi + i, &op);
                        if (lastblock != -1)
                            accumulated += (lastblock + thisblock) >> 2;
                        lastblock = thisblock;
                    }
                }

                if (ogg_page_granulepos(&og) != -1) {
                    /* pcm offset of last packet on the first audio page */
                    accumulated = ogg_page_granulepos(&og) - accumulated;
                    break;
                }
            }

            /* less than zero?  This is a stream with samples trimmed off
               the beginning, a normal occurrence; set the offset to zero */
            if (accumulated < 0) accumulated = 0;

            vf->pcmlengths[i * 2] = accumulated;
        }

        /* get the PCM length of this link. To do this,
           get the last page of the stream */
        {
            ogg_int64_t end = vf->offsets[i + 1];
            _seek_helper(vf, end);

            while (1) {
                ret = _get_prev_page(vf, &og);
                if (ret < 0) {
                    /* this should not be possible */
                    vorbis_info_clear(vf->vi + i);
                    vorbis_comment_clear(vf->vc + i);
                    break;
                }
                if (ogg_page_granulepos(&og) != -1) {
                    vf->pcmlengths[i * 2 + 1] = ogg_page_granulepos(&og) - vf->pcmlengths[i * 2];
                    break;
                }
                vf->offset = ret;
            }
        }
    }
}

#define OV_EINVAL -131
void __fastcall vorbis_dsp_clear(vorbis_dsp_state* v);                                // 0x00C8F650
int __fastcall vorbis_block_clear(vorbis_block* vb);                                  // 0x00C8F1B0
int __fastcall vorbis_synthesis_halfrate(vorbis_info* vi, int flag);                  // 0x00C8F030

#define INITSET    4
#define OV_HOLE    -3
#define OV_EBADLINK -137
int __fastcall vorbis_synthesis_init(vorbis_dsp_state* v, vorbis_info* vi);           // 0x00C8FF00
int __fastcall vorbis_block_init(vorbis_dsp_state* v, vorbis_block* vb);              // 0x00C8F080
int __fastcall vorbis_synthesis(vorbis_block* vb, ogg_packet* op);                    // 0x00C8EDA0
int __fastcall vorbis_synthesis_blockin(vorbis_dsp_state* v, vorbis_block* vb);       // 0x00C8FF30
int __fastcall vorbis_synthesis_pcmout(vorbis_dsp_state* v, float*** pcm);           // 0x00C908E0

static __declspec(noinline) int _make_decode_ready(OggVorbis_File* vf)                  // 0x00C8A4B0 (static)
{
    if (vf->ready_state > STREAMSET) return 0;
    if (vf->ready_state < STREAMSET) return OV_EFAULT;
    if (vf->seekable) {
        if (vorbis_synthesis_init(&vf->vd, vf->vi + vf->current_link))
            return OV_EBADLINK;
    } else {
        if (vorbis_synthesis_init(&vf->vd, vf->vi))
            return OV_EBADLINK;
    }
    vorbis_block_init(&vf->vd, &vf->vb);
    vf->ready_state = INITSET;
    vf->bittrack = 0.f;
    vf->samptrack = 0.f;
    return 0;
}

static __declspec(noinline) void _decode_clear(OggVorbis_File* vf)                      // 0x00C8A520 (static)
{
    vorbis_dsp_clear(&vf->vd);
    vorbis_block_clear(&vf->vb);
    vf->ready_state = OPENED;
}

static __declspec(noinline) int __stdcall _fetch_and_process_packet(OggVorbis_File* vf, ogg_packet* op_in,
                                                                    int readp, int spanp)   // 0x00C8A540 (static)
{
    ogg_page og;

    /* handle one packet.  Try to fetch it from current stream state */
    /* extract packets from page */
    while (1) {

        /* process a packet if we can.  If the machine isn't loaded,
           neither is a page */
        if (vf->ready_state == INITSET) {
            while (1) {
                ogg_packet op;
                ogg_packet* op_ptr = (op_in ? op_in : &op);
                int result = ogg_stream_packetout(&vf->os, op_ptr);
                ogg_int64_t granulepos;

                op_in = NULL;
                if (result == -1) return (OV_HOLE); /* hole in the data. */
                if (result > 0) {
                    /* got a packet.  process it */
                    granulepos = op_ptr->granulepos;
                    if (!vorbis_synthesis(&vf->vb, op_ptr)) { /* lazy check for lazy
                                                                 header handling.  The
                                                                 header packets aren't
                                                                 audio, so if/when we
                                                                 submit them,
                                                                 vorbis_synthesis will
                                                                 reject them */

                        /* suck in the synthesis data and track bitrate */
                        {
                            int oldsamples = vorbis_synthesis_pcmout(&vf->vd, NULL);
                            /* for proper use of libvorbis within libvorbisfile,
                               oldsamples will always be zero. */
                            if (oldsamples) return (OV_EFAULT);

                            vorbis_synthesis_blockin(&vf->vd, &vf->vb);
                            vf->samptrack += vorbis_synthesis_pcmout(&vf->vd, NULL);
                            vf->bittrack += op_ptr->bytes * 8;
                        }

                        /* update the pcm offset. */
                        if (granulepos != -1 && !op_ptr->e_o_s) {
                            int link = (vf->seekable ? vf->current_link : 0);
                            int i, samples;

                            /* this packet has a pcm_offset on it (the last packet
                               completed on a page carries the offset) After processing
                               (above), we know the pcm position of the *last* sample
                               ready to be returned. Find the offset of the *first*

                               As an aside, this trick is inaccurate if we begin
                               reading anew right at the last page; the end-of-stream
                               granulepos declares the last frame in the stream, and the
                               last packet of the last page may be a partial frame.
                               So, we need a previous granulepos from an in-sequence page
                               to have a reference point.  Thus the !op_ptr->e_o_s clause
                               above */

                            if (vf->seekable && link > 0)
                                granulepos -= vf->pcmlengths[link * 2];
                            if (granulepos < 0) granulepos = 0; /* actually, this
                                                                   shouldn't be possible
                                                                   here unless the stream
                                                                   is very broken */

                            samples = vorbis_synthesis_pcmout(&vf->vd, NULL);

                            granulepos -= samples;
                            for (i = 0; i < link; i++)
                                granulepos += vf->pcmlengths[i * 2 + 1];
                            vf->pcm_offset = granulepos;
                        }
                        return (1);
                    }
                }
                else
                    break;
            }
        }

        if (vf->ready_state >= OPENED) {
            int ret;
            if (!readp) return (0);
            if ((ret = (int)_get_next_page(vf, &og, -1)) < 0) {
                return (OV_EOF); /* eof.
                                    leave unitialized */
            }

            /* bitrate tracking; add the header's bytes here, the body bytes
               are done by packet above */
            vf->bittrack += og.header_len * 8;

            /* has our decoding just traversed a bitstream boundary? */
            if (vf->ready_state == INITSET) {
                if (vf->current_serialno != ogg_page_serialno(&og)) {
                    if (!spanp)
                        return (OV_EOF);

                    _decode_clear(vf);

                    if (!vf->seekable) {
                        vorbis_info_clear(vf->vi);
                        vorbis_comment_clear(vf->vc);
                    }
                }
            }
        }

        /* Do we need to load a new machine before submitting the page? */
        /* This is different in the seekable and non-seekable cases.

           In the seekable case, we already have all the header
           information loaded and cached; we just initialize the machine
           with it and continue on our merry way.

           In the non-seekable (streaming) case, we'll only be at a
           boundary if we just left the previous logical bitstream and
           we're now nominally at the header of the next bitstream
        */

        if (vf->ready_state != INITSET) {
            int link;

            if (vf->ready_state < STREAMSET) {
                if (vf->seekable) {
                    vf->current_serialno = ogg_page_serialno(&og);

                    /* match the serialno to bitstream section.  We use this rather than
                       offset positions to avoid problems near logical bitstream
                       boundaries */
                    for (link = 0; link < vf->links; link++)
                        if (vf->serialnos[link] == vf->current_serialno) break;
                    if (link == vf->links) return (OV_EBADLINK); /* sign of a bogus
                                                                    stream.  error out,
                                                                    leave machine
                                                                    uninitialized */

                    vf->current_link = link;

                    ogg_stream_reset_serialno(&vf->os, vf->current_serialno);
                    vf->ready_state = STREAMSET;

                } else {
                    /* we're streaming */
                    /* fetch the three header packets, build the info struct */

                    int ret = _fetch_headers(vf, vf->vi, vf->vc, &vf->current_serialno, &og);
                    if (ret) return (ret);
                    vf->current_link++;
                    link = 0;
                }
            }

            {
                int ret = _make_decode_ready(vf);
                if (ret < 0) return ret;
            }
        }
        ogg_stream_pagein(&vf->os, &og);
    }
}

__declspec(dllimport) void __cdecl free(void* block);
int __fastcall ogg_stream_clear(ogg_stream_state* os);                                  // 0x00C8CE80
int __fastcall ogg_sync_clear(ogg_sync_state* oy);                                      // 0x00C8D420

int __fastcall ov_clear(OggVorbis_File* vf)                                             // 0x00C8A7E0
{
    if (vf) {
        vorbis_block_clear(&vf->vb);
        vorbis_dsp_clear(&vf->vd);
        ogg_stream_clear(&vf->os);

        if (vf->vi && vf->links) {
            int i;
            for (i = 0; i < vf->links; i++) {
                vorbis_info_clear(vf->vi + i);
                vorbis_comment_clear(vf->vc + i);
            }
            free(vf->vi);
            free(vf->vc);
        }
        if (vf->dataoffsets) free(vf->dataoffsets);
        if (vf->pcmlengths) free(vf->pcmlengths);
        if (vf->serialnos) free(vf->serialnos);
        if (vf->offsets) free(vf->offsets);
        ogg_sync_clear(&vf->oy);
        memset(vf, 0, sizeof(*vf));
    }
    return 0;
}
#pragma auto_inline(on)

int __fastcall ov_halfrate(OggVorbis_File* vf, int flag)                                // 0x00C8A8B0
{
    int i;
    if (vf->vi == 0) return OV_EINVAL;
    if (!vf->seekable) return OV_EINVAL;
    if (vf->ready_state >= STREAMSET)
        _decode_clear(vf);

    for (i = 0; i < vf->links; i++) {
        if (vorbis_synthesis_halfrate(vf->vi + i, flag)) {
            ov_halfrate(vf, 0);
            return OV_EINVAL;
        }
    }
    return 0;
}

int __fastcall vorbis_synthesis_halfrate_p(vorbis_info* vi);                           // 0x00C8F050
#pragma auto_inline(off)
int __fastcall ov_halfrate_p(OggVorbis_File* vf)                                        // 0x00C8A920
{
    if (vf->vi == 0) return OV_EINVAL;
    return vorbis_synthesis_halfrate_p(vf->vi);
}

long __fastcall ov_seekable(OggVorbis_File* vf)                                         // 0x00C8A950
{
    return vf->seekable;
}

long __fastcall ov_bitrate_instant(OggVorbis_File* vf)                                  // 0x00C8A960
{
    int link = (vf->seekable ? vf->current_link : 0);
    long ret;
    if (vf->ready_state < OPENED) return (OV_EINVAL);
    if (vf->samptrack == 0) return (OV_FALSE);
    ret = vf->bittrack / vf->samptrack * vf->vi[link].rate + .5;
    vf->bittrack = 0.f;
    vf->samptrack = 0.f;
    return (ret);
}

ogg_int64_t __fastcall ov_raw_total(OggVorbis_File* vf, int i)                          // 0x00C8AA00
{
    if (vf->ready_state < OPENED) return (OV_EINVAL);
    if (!vf->seekable || i >= vf->links) return (OV_EINVAL);
    if (i < 0) {
        ogg_int64_t acc = 0;
        int i;
        for (i = 0; i < vf->links; i++)
            acc += ov_raw_total(vf, i);
        return (acc);
    } else {
        return (vf->offsets[i + 1] - vf->offsets[i]);
    }
}

ogg_int64_t __fastcall ov_pcm_total(OggVorbis_File* vf, int i)                          // 0x00C8AA80
{
    if (vf->ready_state < OPENED) return (OV_EINVAL);
    if (!vf->seekable || i >= vf->links) return (OV_EINVAL);
    if (i < 0) {
        ogg_int64_t acc = 0;
        int i;
        for (i = 0; i < vf->links; i++)
            acc += ov_pcm_total(vf, i);
        return (acc);
    } else {
        return (vf->pcmlengths[i * 2 + 1]);
    }
}
#pragma auto_inline(on)

#define PARTOPEN 1
int __fastcall ogg_sync_init(ogg_sync_state* oy);                                     // 0x00C8D400
int __fastcall ogg_stream_init(ogg_stream_state* os, int serialno);                   // 0x00C8CE20

int __fastcall ov_raw_seek(OggVorbis_File* vf, ogg_int64_t pos);                       // 0x00C8AB70

static __declspec(noinline) int _ov_initset(OggVorbis_File* vf)                         // 0x00C8C1D0 (static)
{
    while (1) {
        if (vf->ready_state == INITSET) break;
        /* suck in another packet */
        {
            int ret = _fetch_and_process_packet(vf, NULL, 1, 0);
            if (ret < 0 && ret != OV_HOLE) return (ret);
        }
    }
    return 0;
}

static __declspec(noinline) int _ov_initprime(OggVorbis_File* vf)                       // 0x00C8C200 (static)
{
    vorbis_dsp_state* vd = &vf->vd;
    while (1) {
        if (vf->ready_state == INITSET)
            if (vorbis_synthesis_pcmout(vd, 0)) break;

        /* suck in another packet */
        {
            int ret = _fetch_and_process_packet(vf, NULL, 1, 0);
            if (ret < 0 && ret != OV_HOLE) return (ret);
        }
    }
    return 0;
}

static __declspec(noinline) int _open_seekable2(OggVorbis_File* vf)                     // 0x00C8C8C0 (static)
{
    long serialno = vf->current_serialno;
    ogg_int64_t dataoffset = vf->offset, end;
    ogg_page og;

    /* we're partially open and have a first link header state in
       storage in vf */
    /* we can seek, so set out learning all about this file */
    ((PKCBufferedReader*)vf->datasource)->Seek(0, SEEK_ORIGIN_END);
    vf->offset = vf->end = ((PKCBufferedReader*)vf->datasource)->Tell();

    /* We get the offset for the last page of the physical bitstream.
       Most OggVorbis files will contain a single logical bitstream */
    end = _get_prev_page(vf, &og);
    if (end < 0) return ((int)end);

    /* more than one logical bitstream? */
    if (ogg_page_serialno(&og) != serialno) {

        /* Chained bitstream. Bisect-search each logical bitstream
           section.  Do so based on serial number only */
        if (_bisect_forward_serialno(vf, 0, 0, end + 1, serialno, 0) < 0) return (OV_EREAD);

    } else {

        /* Only one logical bitstream */
        if (_bisect_forward_serialno(vf, 0, end, end + 1, serialno, 0)) return (OV_EREAD);

    }

    /* the initial header memory is referenced by vf after; don't free it */
    _prefetch_all_headers(vf, dataoffset);
    return (ov_raw_seek(vf, 0));
}

static __declspec(noinline) int __stdcall _ov_open1(void* f, OggVorbis_File* vf, char* initial, long ibytes)   // 0x00C8C9A0 (static)
{
    int offsettest = -1;
    int ret;
    if (f) {
        if (((PKCBufferedReader*)f)->Seek(0, SEEK_ORIGIN_CURRENT))
            offsettest = (int)((PKCBufferedReader*)f)->Tell();
        else
            offsettest = -1;
    }

    memset(vf, 0, sizeof(*vf));
    vf->datasource = f;

    ogg_sync_init(&vf->oy);

    if (initial) {
        char* buffer = ogg_sync_buffer(&vf->oy, ibytes);
        memcpy(buffer, initial, ibytes);
        ogg_sync_wrote(&vf->oy, ibytes);
    }

    if (offsettest != -1) vf->seekable = 1;

    vf->links = 1;
    vf->vi = (vorbis_info*)calloc(vf->links, sizeof(*vf->vi));
    vf->vc = (vorbis_comment*)calloc(vf->links, sizeof(*vf->vc));
    ogg_stream_init(&vf->os, -1);

    if ((ret = _fetch_headers(vf, vf->vi, vf->vc, &vf->current_serialno, 0)) < 0) {
        vf->datasource = 0;
        ov_clear(vf);
    } else
        vf->ready_state = PARTOPEN;
    return (ret);
}

static __declspec(noinline) int _ov_open2(OggVorbis_File* vf)                           // 0x00C8CA90 (static)
{
    if (vf->ready_state != PARTOPEN) return OV_EINVAL;
    vf->ready_state = OPENED;
    if (vf->seekable) {
        int ret = _open_seekable2(vf);
        if (ret) {
            vf->datasource = NULL;
            ov_clear(vf);
        }
        return (ret);
    } else
        vf->ready_state = STREAMSET;

    return 0;
}

int __fastcall ov_open_callbacks(void* f, OggVorbis_File* vf, char* initial, long ibytes)   // 0x00C8CAE0
{
    int ret = _ov_open1(f, vf, initial, ibytes);
    if (ret) return ret;
    return _ov_open2(vf);
}

int __fastcall ov_test_callbacks(void* f, OggVorbis_File* vf, char* initial, long ibytes)   // 0x00C8CB20
{
    return _ov_open1(f, vf, initial, ibytes);
}



#define OV_ENOSEEK -138
#define OV_EBADPACKET -136
int __fastcall ogg_stream_reset(ogg_stream_state* os);                                 // 0x00C8D970
int __fastcall ogg_page_eos(ogg_page* og);                                             // 0x00C8CD20
int __fastcall ogg_page_continued(ogg_page* og);                                       // 0x00C8CD00
int __fastcall ogg_stream_packetpeek(ogg_stream_state* os, ogg_packet* op);            // 0x00C8DB20
int __fastcall vorbis_synthesis_restart(vorbis_dsp_state* v);                          // 0x00C8FEA0
int __fastcall vorbis_synthesis_trackonly(vorbis_block* vb, ogg_packet* op);           // 0x00C8EEF0
int __fastcall vorbis_synthesis_read(vorbis_dsp_state* v, int samples);                // 0x00C90930
int __fastcall vorbis_info_blocksize(vorbis_info* vi, int zo);                         // 0x00C8DF60

/* seek to an offset relative to the *compressed* data. This also
   scans packets to update the PCM cursor. It will cross a logical
   bitstream boundary, but only if it can't get any packets out of the
   tail of the bitstream we seek to (so no surprises).

   returns zero on success, nonzero on failure */

int __fastcall ov_raw_seek(OggVorbis_File* vf, ogg_int64_t pos)                         // 0x00C8AB70
{
    ogg_stream_state work_os;

    if (vf->ready_state < OPENED) return (OV_EINVAL);
    if (!vf->seekable)
        return (OV_ENOSEEK); /* don't dump machine if we can't seek */

    if (pos < 0 || pos > vf->end) return (OV_EINVAL);

    /* don't yet clear out decoding machine (if it's initialized), in
       the case we're in the same link.  Restart the decode lapping, and
       let _fetch_and_process_packet deal with a potential bitstream
       boundary */
    vf->pcm_offset = -1;
    ogg_stream_reset_serialno(&vf->os,
                              vf->current_serialno); /* must set serialno */
    vorbis_synthesis_restart(&vf->vd);

    _seek_helper(vf, pos);

    /* we need to make sure the pcm_offset is set, but we don't want to
       advance the raw cursor past good packets just to get to the first
       with a granulepos.  That's not equivalent behavior to beginning
       decoding as immediately after the seek position as possible.

       So, a hack.  We use two stream states; a local scratch state and
       the shared vf->os stream state.  We use the local state to
       scan, and the shared state as a buffer for later decode.

       Unfortuantely, on the last page we still advance to last packet
       because the granulepos on the last page is not necessarily on a
       packet boundary, and we need to make sure the granpos is
       correct.
    */

    {
        ogg_page og;
        ogg_packet op;
        int lastblock = 0;
        int accblock = 0;
        int thisblock;
        int eosflag;

        ogg_stream_init(&work_os, vf->current_serialno); /* get the memory ready */
        ogg_stream_reset(&work_os); /* eliminate the spurious OV_HOLE
                                       return from not necessarily
                                       starting from the beginning */

        while (1) {
            if (vf->ready_state >= STREAMSET) {
                /* snarf/scan a packet if we can */
                int result = ogg_stream_packetout(&work_os, &op);

                if (result > 0) {

                    if (vf->vi[vf->current_link].codec_setup) {
                        thisblock = vorbis_packet_blocksize(vf->vi + vf->current_link, &op);
                        if (thisblock < 0) {
                            ogg_stream_packetout(&vf->os, NULL);
                            thisblock = 0;
                        } else {

                            if (eosflag)
                                ogg_stream_packetout(&vf->os, NULL);
                            else
                                if (lastblock) accblock += (lastblock + thisblock) >> 2;
                        }

                        if (op.granulepos != -1) {
                            int i, link = vf->current_link;
                            ogg_int64_t granulepos = op.granulepos - vf->pcmlengths[link * 2];
                            if (granulepos < 0) granulepos = 0;

                            for (i = 0; i < link; i++)
                                granulepos += vf->pcmlengths[i * 2 + 1];
                            vf->pcm_offset = granulepos - accblock;
                            break;
                        }
                        lastblock = thisblock;
                        continue;
                    } else
                        ogg_stream_packetout(&vf->os, NULL);
                }
            }

            if (!lastblock) {
                if (_get_next_page(vf, &og, -1) < 0) {
                    vf->pcm_offset = ov_pcm_total(vf, -1);
                    break;
                }
            } else {
                /* huh?  Bogus stream with packets but no granulepos */
                vf->pcm_offset = -1;
                break;
            }

            /* has our decoding just traversed a bitstream boundary? */
            if (vf->ready_state >= STREAMSET)
                if (vf->current_serialno != ogg_page_serialno(&og)) {
                    _decode_clear(vf); /* clear out stream state */
                    ogg_stream_clear(&work_os);
                }

            if (vf->ready_state < STREAMSET) {
                int link;

                vf->current_serialno = ogg_page_serialno(&og);
                for (link = 0; link < vf->links; link++)
                    if (vf->serialnos[link] == vf->current_serialno) break;
                if (link == vf->links) goto seek_error; /* sign of a bogus stream.
                                                           error out, leave
                                                           machine uninitialized */
                vf->current_link = link;

                ogg_stream_reset_serialno(&vf->os, vf->current_serialno);
                ogg_stream_reset_serialno(&work_os, vf->current_serialno);
                vf->ready_state = STREAMSET;

            }

            ogg_stream_pagein(&vf->os, &og);
            ogg_stream_pagein(&work_os, &og);
            eosflag = ogg_page_eos(&og);
        }
    }

    ogg_stream_clear(&work_os);
    vf->bittrack = 0.f;
    vf->samptrack = 0.f;
    return (0);

seek_error:
    /* dump the machine so we're in a known state */
    vf->pcm_offset = -1;
    ogg_stream_clear(&work_os);
    _decode_clear(vf);
    return OV_EBADLINK;
}

/* Page granularity seek (faster than sample granularity because we
   don't do the last bit of decode to find a specific sample).

   Seek to the last [granule marked] page preceeding the specified pos
   location, such that decoding past the returned point will quickly
   arrive at the requested position. */
int __fastcall ov_pcm_seek_page(OggVorbis_File* vf, ogg_int64_t pos)                    // 0x00C8AE90
{
    int link = -1;
    ogg_int64_t result = 0;
    ogg_int64_t total = ov_pcm_total(vf, -1);

    if (vf->ready_state < OPENED) return (OV_EINVAL);
    if (!vf->seekable) return (OV_ENOSEEK);

    if (pos < 0 || pos > total) return (OV_EINVAL);

    /* which bitstream section does this pcm offset occur in? */
    for (link = vf->links - 1; link >= 0; link--) {
        total -= vf->pcmlengths[link * 2 + 1];
        if (pos >= total) break;
    }

    /* search within the logical bitstream for the page with the highest
       pcm_pos preceeding (or equal to) pos.  There is a danger here;
       missing pages or incorrect frame number information in the
       bitstream could make our task impossible.  Account for that (it
       would be an error condition) */

    /* new search algorithm by HB (Nicholas Vinen) */
    {
        ogg_int64_t end = vf->offsets[link + 1];
        ogg_int64_t begin = vf->offsets[link];
        ogg_int64_t begintime = vf->pcmlengths[link * 2];
        ogg_int64_t endtime = vf->pcmlengths[link * 2 + 1] + begintime;
        ogg_int64_t target = pos - total + begintime;
        ogg_int64_t best = begin;

        ogg_page og;
        while (begin < end) {
            ogg_int64_t bisect;

            if (end - begin < CHUNKSIZE) {
                bisect = begin;
            } else {
                /* take a (pretty decent) guess. */
                bisect = begin +
                    (target - begintime) * (end - begin) / (endtime - begintime) - CHUNKSIZE;
                if (bisect <= begin)
                    bisect = begin + 1;
            }

            _seek_helper(vf, bisect);

            while (begin < end) {
                result = _get_next_page(vf, &og, end - vf->offset);
                if (result == OV_EREAD) goto seek_error;
                if (result < 0) {
                    if (bisect <= begin + 1)
                        end = begin; /* found it */
                    else {
                        if (bisect == 0) goto seek_error;
                        bisect -= CHUNKSIZE;
                        if (bisect <= begin) bisect = begin + 1;
                        _seek_helper(vf, bisect);
                    }
                } else {
                    ogg_int64_t granulepos = ogg_page_granulepos(&og);
                    if (granulepos == -1) continue;
                    if (granulepos < target) {
                        best = result;  /* raw offset of packet with granulepos */
                        begin = vf->offset; /* raw offset of next page */
                        begintime = granulepos;

                        if (target - begintime > 44100) break;
                        bisect = begin; /* *not* begin + 1 */
                    } else {
                        if (bisect <= begin + 1)
                            end = begin;  /* found it */
                        else {
                            if (end == vf->offset) { /* we're pretty close - we'd be stuck in */
                                end = result;
                                bisect -= CHUNKSIZE; /* an endless loop otherwise. */
                                if (bisect <= begin) bisect = begin + 1;
                                _seek_helper(vf, bisect);
                            } else {
                                end = result;
                                endtime = granulepos;
                                break;
                            }
                        }
                    }
                }
            }
        }

        /* found our page. seek to it, update pcm offset. Easier case than
           raw_seek, don't keep packets preceeding granulepos. */
        {
            ogg_page og;
            ogg_packet op;

            /* seek */
            _seek_helper(vf, best);
            vf->pcm_offset = -1;

            if (_get_next_page(vf, &og, -1) < 0) return (OV_EOF); /* shouldn't happen */

            if (link != vf->current_link) {
                /* Different link; dump entire decode machine */
                _decode_clear(vf);

                vf->current_link = link;
                vf->current_serialno = ogg_page_serialno(&og);
                vf->ready_state = STREAMSET;

            } else {
                vorbis_synthesis_restart(&vf->vd);
            }

            ogg_stream_reset_serialno(&vf->os, vf->current_serialno);
            ogg_stream_pagein(&vf->os, &og);

            /* pull out all but last packet; the one with granulepos */
            while (1) {
                result = ogg_stream_packetpeek(&vf->os, &op);
                if (result == 0) {
                    /* !!! the packet finishing this page originated on a
                       preceeding page. Keep fetching previous pages until we
                       get one with a granulepos or without the 'continued' flag
                       set.  Then just use raw_seek for simplicity. */

                    _seek_helper(vf, best);

                    while (1) {
                        result = _get_prev_page(vf, &og);
                        if (result < 0) goto seek_error;
                        if (ogg_page_granulepos(&og) > -1 ||
                            !ogg_page_continued(&og)) {
                            return ov_raw_seek(vf, result);
                        }
                        vf->offset = result;
                    }
                }
                if (result < 0) {
                    result = OV_EBADPACKET;
                    goto seek_error;
                }
                if (op.granulepos != -1) {
                    vf->pcm_offset = op.granulepos - vf->pcmlengths[vf->current_link * 2];
                    if (vf->pcm_offset < 0) vf->pcm_offset = 0;
                    vf->pcm_offset += total;
                    break;
                } else
                    result = ogg_stream_packetout(&vf->os, NULL);
            }
        }
    }

    /* verify result */
    if (vf->pcm_offset > pos || pos > ov_pcm_total(vf, -1)) {
        result = OV_EFAULT;
        goto seek_error;
    }
    vf->bittrack = 0.f;
    vf->samptrack = 0.f;
    return (0);

seek_error:
    /* dump machine so we're in a known state */
    vf->pcm_offset = -1;
    _decode_clear(vf);
    return (int)result;
}

/* seek to a sample offset relative to the decompressed pcm stream
   returns zero on success, nonzero on failure */

int __fastcall ov_pcm_seek(OggVorbis_File* vf, ogg_int64_t pos)                         // 0x00C8B490
{
    int thisblock, lastblock = 0;
    int ret = ov_pcm_seek_page(vf, pos);
    if (ret < 0) return (ret);
    if ((ret = _make_decode_ready(vf))) return ret;

    /* discard leading packets we don't need for the lapping of the
       position we want; don't decode them */

    while (1) {
        ogg_packet op;
        ogg_page og;

        int ret = ogg_stream_packetpeek(&vf->os, &op);
        if (ret > 0) {
            thisblock = vorbis_packet_blocksize(vf->vi + vf->current_link, &op);
            if (thisblock < 0) {
                ogg_stream_packetout(&vf->os, NULL);
                continue; /* non audio packet */
            }
            if (lastblock) vf->pcm_offset += (lastblock + thisblock) >> 2;

            if (vf->pcm_offset + ((thisblock +
                                   vorbis_info_blocksize(vf->vi, 1)) >> 2) >= pos) break;

            /* remove the packet from packet queue and track its granulepos */
            ogg_stream_packetout(&vf->os, NULL);
            vorbis_synthesis_trackonly(&vf->vb, &op);  /* set up a vb with
                                                          only tracking, no
                                                          pcm_decode */
            vorbis_synthesis_blockin(&vf->vd, &vf->vb);

            /* end of logical stream case is hard, especially with exact
               length positioning. */

            if (op.granulepos > -1) {
                int i;
                /* always believe the stream markers */
                vf->pcm_offset = op.granulepos - vf->pcmlengths[vf->current_link * 2];
                if (vf->pcm_offset < 0) vf->pcm_offset = 0;
                for (i = 0; i < vf->current_link; i++)
                    vf->pcm_offset += vf->pcmlengths[i * 2 + 1];
            }

            lastblock = thisblock;

        } else {
            if (ret < 0 && ret != OV_HOLE) break;

            /* suck in a new page */
            if (_get_next_page(vf, &og, -1) < 0) break;
            if (vf->current_serialno != ogg_page_serialno(&og)) _decode_clear(vf);

            if (vf->ready_state < STREAMSET) {
                int link;

                vf->current_serialno = ogg_page_serialno(&og);
                for (link = 0; link < vf->links; link++)
                    if (vf->serialnos[link] == vf->current_serialno) break;
                if (link == vf->links) return (OV_EBADLINK);
                vf->current_link = link;

                ogg_stream_reset_serialno(&vf->os, vf->current_serialno);
                vf->ready_state = STREAMSET;
                ret = _make_decode_ready(vf);
                if (ret) return ret;
                lastblock = 0;
            }

            ogg_stream_pagein(&vf->os, &og);
        }
    }

    vf->bittrack = 0.f;
    vf->samptrack = 0.f;
    /* discard samples until we reach the desired position. Crossing a
       logical bitstream boundary with abandon is OK. */
    while (vf->pcm_offset < pos) {
        ogg_int64_t target = pos - vf->pcm_offset;
        long samples = vorbis_synthesis_pcmout(&vf->vd, NULL);

        if (samples > target) samples = (long)target;
        vorbis_synthesis_read(&vf->vd, samples);
        vf->pcm_offset += samples;

        if (samples < target)
            if (_fetch_and_process_packet(vf, NULL, 1, 1) <= 0)
                vf->pcm_offset = ov_pcm_total(vf, -1); /* eof */
    }
    return 0;
}


/* ---- seeking by time (ov_time_total 0x00C8AAF0, ov_time_seek 0x00C8B770) ---- */
#pragma auto_inline(off)
__declspec(noinline) double __fastcall ov_time_total(OggVorbis_File* vf, int i)   // 0x00C8AAF0 (same-TU body)
{
    if (vf->ready_state < OPENED) return (OV_EINVAL);
    if (!vf->seekable || i >= vf->links) return (OV_EINVAL);
    if (i < 0) {
        double acc = 0;
        int i;
        for (i = 0; i < vf->links; i++)
            acc += ov_time_total(vf, i);
        return (acc);
    } else {
        return ((double)(vf->pcmlengths[i * 2 + 1]) / vf->vi[i].rate);
    }
}
#pragma auto_inline(on)

int __fastcall ov_time_seek(OggVorbis_File* vf, double seconds)
{
    /* translate time to PCM position and call ov_pcm_seek */

    int link = -1;
    ogg_int64_t pcm_total = ov_pcm_total(vf, -1);
    double time_total = ov_time_total(vf, -1);

    if (vf->ready_state < OPENED) return (OV_EINVAL);
    if (!vf->seekable) return (OV_ENOSEEK);
    if (seconds < 0 || seconds > time_total) return (OV_EINVAL);

    /* which bitstream section does this time offset occur in? */
    for (link = vf->links - 1; link >= 0; link--) {
        pcm_total -= vf->pcmlengths[link * 2 + 1];
        time_total -= ov_time_total(vf, link);
        if (seconds >= time_total) break;
    }

    /* enough information to convert time offset to pcm offset */
    {
        ogg_int64_t target = pcm_total + (seconds - time_total) * vf->vi[link].rate;
        return (ov_pcm_seek(vf, target));
    }
}

#pragma auto_inline(off)
int __fastcall ov_time_seek_page(OggVorbis_File* vf, double seconds)                    // 0x00C8B880
{
    /* translate time to PCM position and call ov_pcm_seek_page */

    int link = -1;
    ogg_int64_t pcm_total = ov_pcm_total(vf, -1);
    double time_total = ov_time_total(vf, -1);

    if (vf->ready_state < OPENED) return (OV_EINVAL);
    if (!vf->seekable) return (OV_ENOSEEK);
    if (seconds < 0 || seconds > time_total) return (OV_EINVAL);

    /* which bitstream section does this time offset occur in? */
    for (link = vf->links - 1; link >= 0; link--) {
        pcm_total -= vf->pcmlengths[link * 2 + 1];
        time_total -= ov_time_total(vf, link);
        if (seconds >= time_total) break;
    }

    /* enough information to convert time offset to pcm offset */
    {
        ogg_int64_t target = pcm_total + (seconds - time_total) * vf->vi[link].rate;
        return (ov_pcm_seek_page(vf, target));
    }
}

ogg_int64_t __fastcall ov_pcm_tell(OggVorbis_File* vf)                                  // 0x00C8B9B0
{
    if (vf->ready_state < OPENED) return (OV_EINVAL);
    return (vf->pcm_offset);
}

double __fastcall ov_time_tell(OggVorbis_File* vf)                                      // 0x00C8B9D0
{
    int link = 0;
    ogg_int64_t pcm_total = 0;
    double time_total = 0.f;

    if (vf->ready_state < OPENED) return (OV_EINVAL);
    if (vf->seekable) {
        pcm_total = ov_pcm_total(vf, -1);
        time_total = ov_time_total(vf, -1);

        /* which bitstream section does this time offset occur in? */
        for (link = vf->links - 1; link >= 0; link--) {
            pcm_total -= vf->pcmlengths[link * 2 + 1];
            time_total -= ov_time_total(vf, link);
            if (vf->pcm_offset >= pcm_total) break;
        }
    }

    return ((double)time_total + (double)(vf->pcm_offset - pcm_total) / vf->vi[link].rate);
}
#pragma auto_inline(on)


/* ---- vorbisfile.c decode entry points (ov_read 0x00C8BB20, ov_read_float 0x00C8BEE0) ---- */
__declspec(noinline) vorbis_info * __fastcall ov_info(OggVorbis_File *vf,int link){         /* 0x00C8BAB0 (same TU: leaves ecx alone) */
  if(vf->seekable){
    if(link<0)
      if(vf->ready_state>=STREAMSET)
        return vf->vi+vf->current_link;
      else
        return vf->vi;
    else
      if(link>=vf->links)
        return NULL;
      else
        return vf->vi+link;
  }else{
    return vf->vi;
  }
}
#pragma auto_inline(off)
vorbis_comment* __fastcall ov_comment(OggVorbis_File* vf, int link)                     // 0x00C8BAE0
{
    if (vf->seekable) {
        if (link < 0)
            if (vf->ready_state >= STREAMSET)
                return vf->vc + vf->current_link;
            else
                return vf->vc;
        else
            if (link >= vf->links)
                return 0;
            else
                return vf->vc + link;
    } else {
        return vf->vc;
    }
}

int __fastcall host_is_big_endian(void)                                                 // 0x00C8BB10
{
    long pattern = 0xfeedface;          // ogg_int32_t
    unsigned char* bytewise = (unsigned char*)&pattern;
    if (bytewise[0] == 0xfe) return 1;
    return 0;
}
#pragma auto_inline(on)
static __declspec(noinline) int __stdcall vorbis_ftoi(double f){  /* 0x00C89BE0: os.h's static vorbis_ftoi, same TU, through the shared ASM_RULES header (NF510, R509-1: file-static like os.h's `static __inline`, C name _vorbis_ftoi@8 inside this extern "C" block) */
	int i;
	VORBIS_FTOI(i, f);
	return i;
}
#define vorbis_fpu_setround(vorbis_fpu_control) {}
#define vorbis_fpu_restore(vorbis_fpu_control) {}
typedef int vorbis_fpu_control;

long __fastcall ov_read(OggVorbis_File *vf,char *buffer,int length,
		    int bigendianp,int word,int sgned,int *bitstream){
  int i,j;
  int host_endian = host_is_big_endian();

  float **pcm;
  long samples;

  if(vf->ready_state<OPENED)return(OV_EINVAL);

  while(1){
    if(vf->ready_state==INITSET){
      samples=vorbis_synthesis_pcmout(&vf->vd,&pcm);
      if(samples)break;
    }

    /* suck in another packet */
    {
      int ret=_fetch_and_process_packet(vf,NULL,1,1);
      if(ret==OV_EOF)
	return(0);
      if(ret<=0)
	return(ret);
    }

  }

  if(samples>0){
  
    /* yay! proceed to pack data into the byte buffer */
    
    long channels=ov_info(vf,-1)->channels;
    long bytespersample=word * channels;
    vorbis_fpu_control fpu;
    if(samples>length/bytespersample)samples=length/bytespersample;

    if(samples <= 0)
      return OV_EINVAL;
    
    /* a tight loop to pack each size */
    {
      int val=0;
      if(word==1){
	int off=(sgned?0:128);
	vorbis_fpu_setround(&fpu);
	for(j=0;j<samples;j++)
	  for(i=0;i<channels;i++){
	    val=vorbis_ftoi(pcm[i][j]*128.f);
	    if(val>127)val=127;
	    else if(val<-128)val=-128;
	    *buffer++=val+off;
	  }
	vorbis_fpu_restore(fpu);
      }else{
	int off=(sgned?0:32768);
	
	if(host_endian==bigendianp){
	  if(sgned){
	    
	    vorbis_fpu_setround(&fpu);
	    for(i=0;i<channels;i++) { /* It's faster in this order */
	      float *src=pcm[i];
	      short *dest=((short *)buffer)+i;
	      for(j=0;j<samples;j++) {
		val=vorbis_ftoi(src[j]*32768.f);
		if(val>32767)val=32767;
		else if(val<-32768)val=-32768;
		*dest=val;
		dest+=channels;
	      }
	    }
	    vorbis_fpu_restore(fpu);
	    
	  }else{
	    
	    vorbis_fpu_setround(&fpu);
	    for(i=0;i<channels;i++) {
	      float *src=pcm[i];
	      short *dest=((short *)buffer)+i;
	      for(j=0;j<samples;j++) {
		val=vorbis_ftoi(src[j]*32768.f);
		if(val>32767)val=32767;
		else if(val<-32768)val=-32768;
		*dest=val+off;
		dest+=channels;
	      }
	    }
	    vorbis_fpu_restore(fpu);
	    
	  }
	}else if(bigendianp){
	  
	  vorbis_fpu_setround(&fpu);
	  for(j=0;j<samples;j++)
	    for(i=0;i<channels;i++){
	      val=vorbis_ftoi(pcm[i][j]*32768.f);
	      if(val>32767)val=32767;
	      else if(val<-32768)val=-32768;
	      val+=off;
	      *buffer++=(val>>8);
	      *buffer++=(val&0xff);
	    }
	  vorbis_fpu_restore(fpu);
	  
	}else{
	  int val;
	  vorbis_fpu_setround(&fpu);
	  for(j=0;j<samples;j++)
	    for(i=0;i<channels;i++){
	      val=vorbis_ftoi(pcm[i][j]*32768.f);
	      if(val>32767)val=32767;
	      else if(val<-32768)val=-32768;
	      val+=off;
	      *buffer++=(val&0xff);
	      *buffer++=(val>>8);
	  	}
	  vorbis_fpu_restore(fpu);  
	  
	}
      }
    }
    
    vorbis_synthesis_read(&vf->vd,samples);
    vf->pcm_offset+=samples;
    if(bitstream)*bitstream=vf->current_link;
    return(samples*bytespersample);
  }else{
    return(samples);
  }
}

long __fastcall ov_read_float(OggVorbis_File *vf,float ***pcm_channels,int length,
		   int *bitstream){

  if(vf->ready_state<OPENED)return(OV_EINVAL);

  while(1){
    if(vf->ready_state==INITSET){
      float **pcm;
      long samples=vorbis_synthesis_pcmout(&vf->vd,&pcm);
      if(samples){
	if(pcm_channels)*pcm_channels=pcm;
	if(samples>length)samples=length;
	vorbis_synthesis_read(&vf->vd,samples);
	vf->pcm_offset+=samples;
	if(bitstream)*bitstream=vf->current_link;
	return samples;

      }
    }

    /* suck in another packet */
    {
      int ret=_fetch_and_process_packet(vf,NULL,1,1);
      if(ret==OV_EOF)return(0);
      if(ret<=0)return(ret);
    }

  }
}

/* ---- crosslapping (_ov_splice 0x00C8BF90, _ov_getlap 0x00C8C240, ov_crosslap 0x00C8C3E0, _ov_64_seek_lap 0x00C8C580, _ov_d_seek_lap 0x00C8C730) ---- */
void* __cdecl _alloca(unsigned int size);
#pragma intrinsic(_alloca)
#define alloca _alloca
float* __fastcall vorbis_window(vorbis_dsp_state* v, int W);                            // 0x00C90C80

static __declspec(noinline) void __stdcall _ov_splice(float **pcm,float **lappcm,
                       int n1, int n2,
                       int ch1, int ch2,
                       float *w1, float *w2){
  int i,j;
  float *w=w1;
  int n=n1;

  if(n1>n2){
    n=n2;
    w=w2;
  }

  /* splice */
  for(j=0;j<ch1 && j<ch2;j++){
    float *s=lappcm[j];
    float *d=pcm[j];

    for(i=0;i<n;i++){
      float wd=w[i]*w[i];
      float ws=1.-wd;
      d[i]=d[i]*wd + s[i]*ws;
    }
  }
  /* window from zero */
  for(;j<ch2;j++){
    float *d=pcm[j];
    for(i=0;i<n;i++){
      float wd=w[i]*w[i];
      d[i]=d[i]*wd;
    }
  }

}

int __fastcall vorbis_synthesis_lapout(vorbis_dsp_state* v, float*** pcm);        // 0x00C90950
#pragma auto_inline(off)
static __declspec(noinline) void __stdcall _ov_getlap(OggVorbis_File* vf, vorbis_info* vi, vorbis_dsp_state* vd,
                                                     float** lappcm, int lapsize)   // 0x00C8C240 (static)
{
    int lapcount = 0, i;
    float** pcm;

    /* try first to decode the lapping data */
    while (lapcount < lapsize) {
        int samples = vorbis_synthesis_pcmout(vd, &pcm);
        if (samples) {
            if (samples > lapsize - lapcount) samples = lapsize - lapcount;
            for (i = 0; i < vi->channels; i++)
                memcpy(lappcm[i] + lapcount, pcm[i], sizeof(**pcm) * samples);
            lapcount += samples;
            vorbis_synthesis_read(vd, samples);
        } else {
            /* suck in another packet */
            int ret = _fetch_and_process_packet(vf, NULL, 1, 0); /* do *not* span */
            if (ret == OV_EOF) break;
        }
    }
    if (lapcount < lapsize) {
        /* failed to get lapping data from normal decode; pry it from the
           postextrapolation buffering, or the second half of the MDCT
           from the last packet */
        int samples = vorbis_synthesis_lapout(&vf->vd, &pcm);
        if (samples == 0) {
            for (i = 0; i < vi->channels; i++)
                memset(lappcm[i] + lapcount, 0, sizeof(**pcm) * lapsize - lapcount);
            lapcount = lapsize;
        } else {
            if (samples > lapsize - lapcount) samples = lapsize - lapcount;
            for (i = 0; i < vi->channels; i++)
                memcpy(lappcm[i] + lapcount, pcm[i], sizeof(**pcm) * samples);
            lapcount += samples;
        }
    }
}
#pragma auto_inline(on)

void __fastcall _analysis_output_always(char *base,int i,float *v,int n,int bark,int dB,ogg_int64_t off);   /* 0x00C90D60 */

int __fastcall ov_crosslap(OggVorbis_File *vf1,OggVorbis_File *vf2){
  vorbis_info *vi1,*vi2;
  float **lappcm;
  float **pcm;
  float *w1,*w2;
  int n1,n2,i,ret,hs1,hs2;

  if(vf1==vf2)return(0); /* degenerate case */
  if(vf1->ready_state<OPENED)return(OV_EINVAL);
  if(vf2->ready_state<OPENED)return(OV_EINVAL);

  /* the relevant overlap buffers must be pre-checked and pre-primed
     before looking at settings in the event that priming would cross
     a bitstream boundry.  So, do it now */

  ret=_ov_initset(vf1);
  if(ret)return(ret);
  ret=_ov_initprime(vf2);
  if(ret)return(ret);

  vi1=ov_info(vf1,-1);
  vi2=ov_info(vf2,-1);
  hs1=ov_halfrate_p(vf1);
  hs2=ov_halfrate_p(vf2);

  lappcm=(float **)alloca(sizeof(*lappcm)*vi1->channels);
  n1=vorbis_info_blocksize(vi1,0)>>(1+hs1);
  n2=vorbis_info_blocksize(vi2,0)>>(1+hs2);
  w1=vorbis_window(&vf1->vd,0);
  w2=vorbis_window(&vf2->vd,0);

  for(i=0;i<vi1->channels;i++)
    lappcm[i]=(float *)alloca(sizeof(**lappcm)*n1);

  _ov_getlap(vf1,vi1,&vf1->vd,lappcm,n1);

  /* have a lapping buffer from vf1; now to splice it into the lapping
     buffer of vf2 */
  /* consolidate and expose the buffer. */
  vorbis_synthesis_lapout(&vf2->vd,&pcm);
  _analysis_output_always("pcmL",0,pcm[0],n1*2,0,0,0);
  _analysis_output_always("pcmR",0,pcm[1],n1*2,0,0,0);

  /* splice */
  _ov_splice(pcm,lappcm,n1,n2,vi1->channels,vi2->channels,w1,w2);

  /* done */
  return(0);
}

static int __stdcall _ov_64_seek_lap(OggVorbis_File *vf,ogg_int64_t pos,
                           int (__fastcall *localseek)(OggVorbis_File *,ogg_int64_t)){
  vorbis_info *vi;
  float **lappcm;
  float **pcm;
  float *w1,*w2;
  int n1,n2,ch1,ch2,hs;
  int i,ret;

  if(vf->ready_state<OPENED)return(OV_EINVAL);
  ret=_ov_initset(vf);
  if(ret)return(ret);
  vi=ov_info(vf,-1);
  hs=ov_halfrate_p(vf);

  ch1=vi->channels;
  n1=vorbis_info_blocksize(vi,0)>>(1+hs);
  w1=vorbis_window(&vf->vd,0);  /* window arrays from libvorbis are
                                   persistent; even if the decode state
                                   from this link gets dumped, this
                                   window array continues to exist */

  lappcm=(float **)alloca(sizeof(*lappcm)*ch1);
  for(i=0;i<ch1;i++)
    lappcm[i]=(float *)alloca(sizeof(**lappcm)*n1);
  _ov_getlap(vf,vi,&vf->vd,lappcm,n1);

  /* have lapping data; seek and prime the buffer */
  ret=localseek(vf,pos);
  if(ret)return ret;
  ret=_ov_initprime(vf);
  if(ret)return(ret);

 /* Guard against cross-link changes; they're perfectly legal */
  vi=ov_info(vf,-1);
  ch2=vi->channels;
  n2=vorbis_info_blocksize(vi,0)>>(1+hs);
  w2=vorbis_window(&vf->vd,0);

  /* consume and process the lapping data */
  vorbis_synthesis_lapout(&vf->vd,&pcm);

  /* splice */
  _ov_splice(pcm,lappcm,n1,n2,ch1,ch2,w1,w2);

  /* done */
  return(0);
}

int __fastcall ov_raw_seek_lap(OggVorbis_File *vf,ogg_int64_t pos){
  return _ov_64_seek_lap(vf,pos,ov_raw_seek);
}

int __fastcall ov_pcm_seek_lap(OggVorbis_File *vf,ogg_int64_t pos){
  return _ov_64_seek_lap(vf,pos,ov_pcm_seek);
}

int __fastcall ov_pcm_seek_page_lap(OggVorbis_File *vf,ogg_int64_t pos){
  return _ov_64_seek_lap(vf,pos,ov_pcm_seek_page);
}

static int __stdcall _ov_d_seek_lap(OggVorbis_File *vf,double pos,
                           int (__fastcall *localseek)(OggVorbis_File *,double)){
  vorbis_info *vi;
  float **lappcm;
  float **pcm;
  float *w1,*w2;
  int n1,n2,ch1,ch2,hs;
  int i,ret;

  if(vf->ready_state<OPENED)return(OV_EINVAL);
  ret=_ov_initset(vf);
  if(ret)return(ret);
  vi=ov_info(vf,-1);
  hs=ov_halfrate_p(vf);

  ch1=vi->channels;
  n1=vorbis_info_blocksize(vi,0)>>(1+hs);
  w1=vorbis_window(&vf->vd,0);  /* window arrays from libvorbis are
                                   persistent; even if the decode state
                                   from this link gets dumped, this
                                   window array continues to exist */

  lappcm=(float **)alloca(sizeof(*lappcm)*ch1);
  for(i=0;i<ch1;i++)
    lappcm[i]=(float *)alloca(sizeof(**lappcm)*n1);
  _ov_getlap(vf,vi,&vf->vd,lappcm,n1);

  /* have lapping data; seek and prime the buffer */
  ret=localseek(vf,pos);
  if(ret)return ret;
  ret=_ov_initprime(vf);
  if(ret)return(ret);

 /* Guard against cross-link changes; they're perfectly legal */
  vi=ov_info(vf,-1);
  ch2=vi->channels;
  n2=vorbis_info_blocksize(vi,0)>>(1+hs);
  w2=vorbis_window(&vf->vd,0);

  /* consume and process the lapping data */
  vorbis_synthesis_lapout(&vf->vd,&pcm);

  /* splice */
  _ov_splice(pcm,lappcm,n1,n2,ch1,ch2,w1,w2);

  /* done */
  return(0);
}


int __fastcall ov_time_seek_lap(OggVorbis_File *vf,double pos){
  return _ov_d_seek_lap(vf,pos,ov_time_seek);
}

int __fastcall ov_time_seek_page_lap(OggVorbis_File *vf,double pos){
  return _ov_d_seek_lap(vf,pos,ov_time_seek_page);
}

}   // extern "C"

/* ---- ov_bitrate 0x00C8CB70 ---- */
extern "C" __declspec(dllimport) double __cdecl floor(double);               // IAT [0x01440100]
#define rint(x)   (floor((x)+0.5f))                                           // os.h (MSVC branch)

extern "C" long __fastcall ov_bitrate(OggVorbis_File *vf,int i){
  if(vf->ready_state<OPENED)return(OV_EINVAL);
  if(i>=vf->links)return(OV_EINVAL);
  if(!vf->seekable && i!=0)return(ov_bitrate(vf,0));
  if(i<0){
    ogg_int64_t bits=0;
    int i;
    float br;
    for(i=0;i<vf->links;i++)
      bits+=(vf->offsets[i+1]-vf->dataoffsets[i])*8;
    /* This once read: return(rint(bits/ov_time_total(vf,-1)));
     * gcc 3.x on x86 miscompiled this at optimisation level 2 and above,
     * so this is slightly transformed to make it work.
     */
    double seconds=ov_time_total(vf,-1);
    br = bits/seconds;
    return((float)floor((double)(br+0.5f)));   /* rint(br) of a float: math.h has `float floor(float)` in C++, and it is these two conversions */
  }else{
    if(vf->seekable){
      /* return the actual bitrate */
      return(rint((vf->offsets[i+1]-vf->dataoffsets[i])*8/ov_time_total(vf,i)));
    }else{
      /* return nominal if set */
      if(vf->vi[i].bitrate_nominal>0){
	return vf->vi[i].bitrate_nominal;
      }else{
	if(vf->vi[i].bitrate_upper>0){
	  if(vf->vi[i].bitrate_lower>0){
	    return (vf->vi[i].bitrate_upper+vf->vi[i].bitrate_lower)/2;
	  }else{
	    return vf->vi[i].bitrate_upper;
	  }
	}
	return(OV_FALSE);
      }
    }
  }
}
