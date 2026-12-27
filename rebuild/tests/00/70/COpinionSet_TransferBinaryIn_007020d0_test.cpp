// Behaviour test for 0x007020D0, COpinionSet::TransferBinaryIn(stream). It links the row's object.
// A count and that many floats are read; what the current source chunk does not hold goes to ReadWithSrcChunkOverflow.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@TransferIn@12=?TransferBinaryIn@COpinionSet@@QAEXAAVCMemoryDataInputStream@@@Z")
#pragma comment(linker, "/alternatename:?resize@?$vector@MV?$allocator@M@std@@@std@@QAEXIABM@Z=@Resize@16")
#pragma comment(linker, "/alternatename:?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z=@ReadOverflow@16")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Stream { void* Table; unsigned long Position; long Size; const unsigned char* Current; unsigned long ChunkPosition; long Left; const unsigned char* Source; };
struct Set { float *First, *Last, *End; };
extern "C" void __fastcall TransferIn(Set* set, int, Stream* stream);

static Set* g_set;
static Stream* g_stream;
static float g_values[8];
static unsigned char* g_to[2];
static long g_bytes[2];
static int g_resized, g_overflows, g_bad;
static unsigned long g_count;
extern "C" void __fastcall Resize(Set* set, int, unsigned long count, const float* value)
{
    if (set != g_set || *value != 0.0f) g_bad = 1;
    ++g_resized; g_count = count;
    if (count == 0) { set->First = set->Last = set->End = 0; return; }
    set->First = g_values; set->Last = g_values + count; set->End = g_values + 8;
}
extern "C" void __fastcall ReadOverflow(Stream* stream, int, unsigned char* to, long bytes)
{
    if (stream != g_stream || g_overflows > 1) { g_bad = 1; return; }
    g_to[g_overflows] = to; g_bytes[g_overflows++] = bytes;
    if (g_resized == 0) *(unsigned long*)to = 3;
}

int main()
{
    struct { unsigned long Count; float Values[4]; } source = { 3, { 0.5f, -1.0f, 2.25f, 9.0f } };
    Set set; Stream s;
    g_set = &set; g_stream = &s;
    // all in the chunk
    for (int i = 0; i < 8; ++i) g_values[i] = 7.0f;
    std::memset(&s, 0xCD, sizeof s); s.Position = 100; s.Current = (unsigned char*)&source; s.Left = 20;
    set.First = set.Last = set.End = 0;
    TransferIn(&set, 0, &s);
    bool ok = !g_bad && g_resized == 1 && g_count == 3 && g_overflows == 0 && s.Position == 116 && s.Left == 4 && s.Current == (unsigned char*)&source.Values[3]
           && g_values[0] == 0.5f && g_values[1] == -1.0f && g_values[2] == 2.25f && g_values[3] == 7.0f && s.ChunkPosition == 0xCDCDCDCD && s.Size == (long)0xCDCDCDCD;
    if (!ok) { std::printf("007020d0_TEST FAIL in the chunk\n"); return 1; }
    // exactly the count and the floats
    s.Position = 0; s.Current = (unsigned char*)&source; s.Left = 16; g_resized = 0;
    TransferIn(&set, 0, &s);
    if (g_bad || g_overflows != 0 || s.Left != 0 || s.Position != 16) { std::printf("007020d0_TEST FAIL exact\n"); return 1; }
    // the floats run over the chunk
    for (int i = 0; i < 8; ++i) g_values[i] = 7.0f;
    s.Position = 0; s.Current = (unsigned char*)&source; s.Left = 15; g_resized = 0;
    TransferIn(&set, 0, &s);
    if (g_bad || g_overflows != 1 || g_to[0] != (unsigned char*)g_values || g_bytes[0] != 12 || s.Left != 11 || s.Position != 4 || g_values[0] != 7.0f) { std::printf("007020d0_TEST FAIL floats over the chunk\n"); return 1; }
    // the count too
    s.Position = 0; s.Current = (unsigned char*)&source; s.Left = 3; g_resized = g_overflows = 0;
    TransferIn(&set, 0, &s);
    if (g_bad || g_overflows != 2 || g_bytes[0] != 4 || g_bytes[1] != 12 || g_count != 3 || s.Position != 0 || s.Left != 3) { std::printf("007020d0_TEST FAIL count over the chunk\n"); return 1; }
    // no floats: nothing more is read
    source.Count = 0; s.Position = 0; s.Current = (unsigned char*)&source; s.Left = 20; g_resized = g_overflows = 0;
    TransferIn(&set, 0, &s);
    if (g_bad || g_resized != 1 || g_count != 0 || g_overflows != 0 || s.Position != 4 || s.Left != 16) { std::printf("007020d0_TEST FAIL empty\n"); return 1; }
    std::printf("007020d0_TEST PASS\n");
    return 0;
}
