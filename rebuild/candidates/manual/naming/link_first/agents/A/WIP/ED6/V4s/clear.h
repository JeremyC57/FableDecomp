// ---- The row's own object (the whole of vorbisfile.c), with the real places of OggVorbis_File (0x2C0 bytes). Every clear function writes down what it got.
namespace row {
struct File { void* Source; int Seekable; __int64 Offset, End; unsigned char Sync[0x1c]; int Links; void* Offsets; void* DataOffsets; void* Serials; void* Lengths; char* Vi; char* Vc; unsigned char Rest[0x270]; };
static struct { File F; unsigned char After[16]; } g_all; static File& g_file = g_all.F; static char g_log[200]; static int g_len;
static void Note(char what, const void* p, const void* base) { g_len += std::sprintf(g_log + g_len, "%c%x ", what, (unsigned)((const char*)p - (const char*)base)); }
static char g_info[3][0x20], g_comment[3][0x10], g_table[4];
static void __cdecl Free(void* p)
{
    if (p == g_info) Note('F', p, g_info); else if (p == g_comment) Note('G', p, g_comment); else Note('t', p, g_table);
}
}
extern "C" {
int __fastcall vorbis_block_clear(void* p) { row::Note('b', p, &row::g_file); return 0; }
void __fastcall vorbis_dsp_clear(void* p) { row::Note('d', p, &row::g_file); }
int __fastcall ogg_stream_clear(void* p) { row::Note('s', p, &row::g_file); return 0; }
int __fastcall ogg_sync_clear(void* p) { row::Note('y', p, &row::g_file); return 0; }
void __fastcall vorbis_info_clear(void* p) { row::Note('i', p, row::g_info); }
void __fastcall vorbis_comment_clear(void* p) { row::Note('c', p, row::g_comment); }
static int* __cdecl ErrnoPlace() { return 0; }
int* (__cdecl* _imp___errno)(void) = ErrnoPlace; double (__cdecl* _imp__floor)(double) = std::floor; void (__cdecl* _imp__free)(void*) = row::Free;                  // the imports
void not_called() { std::printf("unexpected call\n"); std::exit(9); }
int __fastcall ov_clear(row::File* vf);
}
namespace row {
static bool Run(int links, bool info, int tables, const char* wanted)        // tables: bit 0 offsets, 1 dataoffsets, 2 serialnos, 3 pcmlengths
{
    std::memset(&g_all, 0x55, sizeof g_all); g_file.Links = links; g_file.Vi = info ? g_info[0] : 0; g_file.Vc = g_comment[0]; g_len = 0; g_log[0] = 0;
    g_file.Offsets = tables & 1 ? g_table : 0; g_file.DataOffsets = tables & 2 ? g_table + 1 : 0; g_file.Serials = tables & 4 ? g_table + 2 : 0; g_file.Lengths = tables & 8 ? g_table + 3 : 0;
    if (ov_clear(&g_file) != 0 || std::strcmp(g_log, wanted)) { std::printf("%s\n", g_log); return false; }
    for (unsigned i = 0; i < sizeof g_file; ++i) if (((unsigned char*)&g_file)[i]) return false;
    for (int k = 0; k < 16; ++k) if (g_all.After[k] != 0x55) return false;                                   // nothing behind the structure is touched
    return true;
}
static bool RowObject()
{
    g_len = 0; g_log[0] = 0;
    return sizeof(File) == 0x2c0 && ov_clear(0) == 0 && g_len == 0
        && Run(3, true, 15, "b250 d1e0 s78 i0 c0 i20 c10 i40 c20 F0 G0 t1 t3 t2 t0 y18 ")
        && Run(0, true, 5, "b250 d1e0 s78 t2 t0 y18 ") && Run(1, false, 10, "b250 d1e0 s78 t1 t3 y18 ") && Run(1, true, 0, "b250 d1e0 s78 i0 c0 F0 G0 y18 ");
}
}   // namespace row
