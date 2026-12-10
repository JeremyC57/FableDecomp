// Behaviour test for CLandscapeBackgroundTreeNode::LoadHeader (0x00BF7400), compiled from the row itself over the shared headers:
// the header fields land in their members in file order (UWORD map rectangle, UBYTE bands, SLONG file block, min / max box), the
// per-band remap and file block are read only for FirstNonSplitBand..LastBand and only when FirstNonSplitBand < 8, other bands are
// left alone, HasSubPatchLoadInfo is set on every path, and a read that runs past the current source chunk goes through
// CDataInputStream::ReadWithSrcChunkOverflow (here a recorder that serves the bytes from the same buffer).
#include <stdio.h>
#include <string.h>
#define private public
#define protected public
#include "../src/compiled/00/bf/CLandscapeBackgroundTreeNode_LoadHeader_00bf7400.cpp"
#undef private
#undef protected

static int g_overflowCalls;
void CDataInputStream::ReadWithSrcChunkOverflow(unsigned char* dst, long size)
{
    ++g_overflowCalls;
    memcpy(dst, CurrentSourcePtr, size);
    CurrentSourcePtr += size; StreamPos += size; SourceChunkBytesRemaining = 1 << 20;
}

static unsigned char g_buf[512];
static int g_len;
static void PutU16(unsigned short v) { memcpy(g_buf + g_len, &v, 2); g_len += 2; }
static void PutU8(unsigned char v) { g_buf[g_len++] = v; }
static void PutS32(long v) { memcpy(g_buf + g_len, &v, 4); g_len += 4; }
static void PutF(float v) { memcpy(g_buf + g_len, &v, 4); g_len += 4; }
static void Header(unsigned char first_non_split, unsigned char last)
{
    g_len = 0;
    PutU16(0x1234); PutU16(0x2345); PutU16(64); PutU16(32);
    PutU8(1); PutU8(first_non_split); PutU8(last);
    PutS32(1000); PutS32(2000); PutS32(-3);
    PutF(1.5f); PutF(2.5f); PutF(3.5f); PutF(10.0f); PutF(20.0f); PutF(30.0f);
}
static double g_streamStore[64], g_nodeStore[0xE8 / 8];
static CDataInputStream* Stream(long chunk)
{
    memset(g_streamStore, 0, sizeof(g_streamStore));
    CDataInputStream* s = (CDataInputStream*)g_streamStore;
    s->CurrentSourcePtr = g_buf; s->SourceChunkBytesRemaining = chunk; s->StreamPos = 0;
    return s;
}
static CLandscapeBackgroundTreeNode* Node()
{
    memset(g_nodeStore, 0xCD, sizeof(g_nodeStore));
    CLandscapeBackgroundTreeNode* n = (CLandscapeBackgroundTreeNode*)g_nodeStore;
    n->HasSubPatchLoadInfo = false;
    return n;
}
static int CheckCommon(CLandscapeBackgroundTreeNode* n, unsigned char fns, unsigned char last)
{
    if (n->MapX != 0x1234 || n->MapY != 0x2345 || n->Width != 64 || n->Height != 32) return 0;
    if (n->FirstBand != 1 || n->FirstNonSplitBand != fns || n->LastBand != last) return 0;
    if (n->FileBlockPos != 1000 || n->FileBlockSize != 2000 || n->OffsetIntoFileBlock != -3) return 0;
    const C3DVector& mn = n->BoundingBox.MinCoord; const C3DVector& mx = n->BoundingBox.MaxCoord;
    if (mn.X != 1.5f || mn.Y != 2.5f || mn.Z != 3.5f || mx.X != 10.0f || mx.Y != 20.0f || mx.Z != 30.0f) return 0;
    return n->HasSubPatchLoadInfo ? 1 : 0;
}
static int Fail(int k) { printf("BACKGROUND_TREE_LOAD_HEADER_TEST FAIL %d\n", k); return 1; }

int main()
{
    // no split band: no band records read, HasSubPatchLoadInfo set
    Header(8, 8); PutU8(0xEE);
    CLandscapeBackgroundTreeNode* n = Node(); CDataInputStream* s = Stream(1 << 20); g_overflowCalls = 0;
    n->LoadHeader(*s);
    if (!CheckCommon(n, 8, 8) || s->StreamPos != 47 || s->CurrentSourcePtr != g_buf + 47 || g_overflowCalls) return Fail(1);
    if (n->LODLoadInfo[0].FileBlockPos != (long)0xCDCDCDCD) return Fail(2);

    // bands 2..4: three records, bands 0, 1, 5..7 untouched
    Header(2, 4);
    for (int b = 2; b <= 4; ++b) { PutU8((unsigned char)(10 + b)); PutS32(100 * b); PutS32(100 * b + 1); PutS32(100 * b + 2); }
    n = Node(); s = Stream(1 << 20);
    n->LoadHeader(*s);
    if (!CheckCommon(n, 2, 4) || s->StreamPos != (unsigned long)(47 + 3 * 13)) return Fail(3);
    for (int b = 2; b <= 4; ++b) {
        const CLandscapeBackgroundTreeNode::CLODLoadInfo& li = n->LODLoadInfo[b];
        if (li.OptimizedBandRemap != 10 + b || li.FileBlockPos != 100 * b || li.FileBlockSize != 100 * b + 1 || li.OffsetIntoFileBlock != 100 * b + 2) return Fail(4);
    }
    if (n->LODLoadInfo[1].OptimizedBandRemap != 0xCD || n->LODLoadInfo[5].FileBlockPos != (long)0xCDCDCDCD) return Fail(5);

    // split band above the last band: loop body never runs, flag still set
    Header(5, 3); n = Node(); s = Stream(1 << 20);
    n->LoadHeader(*s);
    if (!CheckCommon(n, 5, 3) || s->StreamPos != 47 || n->LODLoadInfo[5].OptimizedBandRemap != 0xCD) return Fail(6);

    // a 3-byte first chunk: the first UWORD fits, the second straddles -> one overflow read, same values
    Header(7, 7); PutU8(9); PutS32(1); PutS32(2); PutS32(3);
    n = Node(); s = Stream(3); g_overflowCalls = 0;
    n->LoadHeader(*s);
    if (!CheckCommon(n, 7, 7) || g_overflowCalls != 1 || n->LODLoadInfo[7].OptimizedBandRemap != 9 || n->LODLoadInfo[7].OffsetIntoFileBlock != 3) return Fail(7);

    printf("BACKGROUND_TREE_LOAD_HEADER_TEST PASS\n");
    return 0;
}
