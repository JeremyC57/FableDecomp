// Behaviour test for CEngineLandscapePatch::LoadHeader (0x00BF3A90), compiled from the row itself: the 36-byte CFileHeader
// (FilePos, DataSize, BoundingBox, ForegroundNeeded) is read in one block and copied into FilePos, FileDataSize, BoundingBox and the
// ForegroundNeeded bit; the other flag bits and members are left alone; a header that does not fit in the current source chunk is
// read through CDataInputStream::ReadWithSrcChunkOverflow (here a recorder that serves the bytes from the same buffer).
#include <stdio.h>
#include <string.h>
#define private public
#define protected public
#include "../src/compiled/00/bf/CEngineLandscapePatch_LoadHeader_00bf3a90.cpp"
#undef private
#undef protected

static int g_overflowCalls;
void CDataInputStream::ReadWithSrcChunkOverflow(unsigned char* dst, long size)
{
    ++g_overflowCalls;
    memcpy(dst, CurrentSourcePtr, size);
    CurrentSourcePtr += size; StreamPos += size; SourceChunkBytesRemaining = 1 << 20;
}

static unsigned char g_buf[64];
static void Header(long file_pos, long size, unsigned char foreground)
{
    float box[6] = { 1.5f, 2.5f, 3.5f, 10.0f, 20.0f, 30.0f };
    memset(g_buf, 0xEE, sizeof(g_buf));
    memcpy(g_buf + 0, &file_pos, 4);
    memcpy(g_buf + 4, &size, 4);
    memcpy(g_buf + 8, box, 24);
    g_buf[0x20] = foreground;
}
static double g_streamStore[16], g_patchStore[72 / 8];
static CMemoryDataInputStream* Stream(long chunk)
{
    memset(g_streamStore, 0, sizeof(g_streamStore));
    CMemoryDataInputStream* s = (CMemoryDataInputStream*)g_streamStore;
    s->CurrentSourcePtr = g_buf; s->SourceChunkBytesRemaining = chunk; s->StreamPos = 5;
    return s;
}
static CEngineLandscapePatch* Patch(unsigned char flags)
{
    memset(g_patchStore, 0xCD, sizeof(g_patchStore));
    unsigned char* p = (unsigned char*)g_patchStore;
    p[0x3C] = flags;
    return (CEngineLandscapePatch*)g_patchStore;
}
static int CheckBox(const CEngineLandscapePatch* p)
{
    const float* f = (const float*)((const unsigned char*)p + 0x20);
    return f[0] == 1.5f && f[1] == 2.5f && f[2] == 3.5f && f[3] == 10.0f && f[4] == 20.0f && f[5] == 30.0f;
}

int main()
{
    int fail = 0;
    // 1. buffered read, ForegroundNeeded set, other flag bits kept.
    Header(0x1234, 0x5678, 1);
    CMemoryDataInputStream* s = Stream(100);
    CEngineLandscapePatch* p = Patch(0x00);
    g_overflowCalls = 0;
    p->LoadHeader(*s);
    if (p->FilePos != 0x1234 || p->FileDataSize != 0x5678) { printf("case 1 fields\n"); fail = 1; }
    if (!CheckBox(p)) { printf("case 1 box\n"); fail = 1; }
    if (((unsigned char*)g_patchStore)[0x3C] != 0x10 || !p->ForegroundNeeded) { printf("case 1 flags\n"); fail = 1; }
    if (s->CurrentSourcePtr != g_buf + 36 || s->SourceChunkBytesRemaining != 64 || s->StreamPos != 41 || g_overflowCalls) { printf("case 1 stream\n"); fail = 1; }
    if (p->MapX != 0xCDCD || p->MapY != 0xCDCD || (size_t)p->Map != 0xCDCDCDCD || p->FastAccessTextureIDCount != 0xCDCD) { printf("case 1 untouched\n"); fail = 1; }
    // 2. ForegroundNeeded cleared, the other four bits (and bits 5..7) kept.
    Header(-7, 0, 0);
    s = Stream(36);
    p = Patch(0xFF);
    p->LoadHeader(*s);
    if (((unsigned char*)g_patchStore)[0x3C] != 0xEF || p->ForegroundNeeded) { printf("case 2 flags\n"); fail = 1; }
    if (p->FilePos != -7 || p->FileDataSize != 0 || !CheckBox(p) || s->SourceChunkBytesRemaining != 0 || g_overflowCalls) { printf("case 2 fields\n"); fail = 1; }
    // 3. the header does not fit in the chunk: one overflow read of 36 bytes.
    Header(99, 77, 1);
    s = Stream(35);
    p = Patch(0x01);
    g_overflowCalls = 0;
    p->LoadHeader(*s);
    if (g_overflowCalls != 1 || s->CurrentSourcePtr != g_buf + 36) { printf("case 3 overflow\n"); fail = 1; }
    if (p->FilePos != 99 || p->FileDataSize != 77 || !CheckBox(p) || ((unsigned char*)g_patchStore)[0x3C] != 0x11) { printf("case 3 fields\n"); fail = 1; }
    if (fail) return 1;
    printf("LANDSCAPE_PATCH_LOADHEADER_TEST PASS\n");
    return 0;
}
