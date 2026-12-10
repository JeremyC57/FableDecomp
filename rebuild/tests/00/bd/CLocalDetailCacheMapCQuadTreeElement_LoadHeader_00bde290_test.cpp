// Behaviour test for CLocalDetailCacheMap::CQuadTreeElement::LoadHeader (0x00BDE290), built from the row source: a 44-byte header in the
// stream's chunk is consumed (pointer/remaining/position advance) and copied field by field to the element (Ego_r.pdb offsets:
// BoundingSphere +0x18, MaxFadeDistance +0x2C, PrimitiveTypeMask +0x30, FileBlockPos/Size/OffsetIntoFileBlock +0x34..+0x3C,
// MapX/MapY/Width/Height +0x40..+0x46); with a short chunk the overflow reader is used; an out-of-range position skips the read and
// copies the header's zeroed sphere.
#include <stdio.h>
#include <string.h>
#include "../src/compiled/00/bd/CLocalDetailCacheMapCQuadTreeElement_LoadHeader_00bde290.cpp"

static int g_OverflowCalls;
static const unsigned char* g_OverflowSource;
void CDataInputStream::ReadWithSrcChunkOverflow(unsigned char* buffer, long size) { ++g_OverflowCalls; memcpy(buffer, g_OverflowSource, size); }

// Raw stand-in with the retail CDataInputStream field offsets (StreamPos +4, CurrentSourcePtr +0xC, SourceChunkBytesRemaining +0x14).
struct CRawStream { void* vtable; unsigned long StreamPos; long StreamSize; const unsigned char* CurrentSourcePtr; unsigned long SourceChunkStreamPos; long SourceChunkBytesRemaining; };
static unsigned char g_Element[sizeof(CLocalDetailCacheMap::CQuadTreeElement)];
template<class T> static T At(int offset) { T v; memcpy(&v, g_Element + offset, sizeof(T)); return v; }

int main()
{
    int bad = 0;
    float sphere[4] = { 1.0f, 2.0f, 3.0f, 4.0f };
    float fade = 50.0f;
    unsigned long words[4] = { 0x55, 100, 200, 8 };
    unsigned short rect[4] = { 10, 11, 12, 13 };
    unsigned char buf[64];
    memcpy(buf, sphere, 16); memcpy(buf + 16, &fade, 4); memcpy(buf + 20, words, 16); memcpy(buf + 36, rect, 8);
    if (sizeof(CLocalDetailCacheMap::CQuadTreeElement::CFileHeader) != 44) bad |= 1;

    CLocalDetailCacheMap::CQuadTreeElement* e = reinterpret_cast<CLocalDetailCacheMap::CQuadTreeElement*>(g_Element);
    CRawStream s; memset(&s, 0, sizeof(s));
    s.StreamPos = 16; s.CurrentSourcePtr = buf; s.SourceChunkBytesRemaining = 60; g_OverflowCalls = 0;
    memset(g_Element, 0xcc, sizeof(g_Element));
    e->LoadHeader(reinterpret_cast<CDataInputStream&>(s));
    if (At<unsigned short>(0x40) != 10 || At<unsigned short>(0x42) != 11 || At<unsigned short>(0x44) != 12 || At<unsigned short>(0x46) != 13 ||
        At<long>(0x34) != 100 || At<long>(0x38) != 200 || At<long>(0x3c) != 8 || At<float>(0x2c) != 50.0f || At<unsigned long>(0x30) != 0x55 ||
        At<float>(0x18) != 1.0f || At<float>(0x20) != 3.0f || At<float>(0x24) != 4.0f) bad |= 2;
    if (At<unsigned char>(0x28) != 0xcc || At<unsigned char>(0x48) != 0xcc) bad |= 2;   // Map and the flag byte untouched
    if (s.StreamPos != 60 || s.SourceChunkBytesRemaining != 16 || s.CurrentSourcePtr != buf + 44 || g_OverflowCalls) bad |= 4;

    // short chunk: the overflow reader fills the header
    memset(g_Element, 0, sizeof(g_Element));
    s.CurrentSourcePtr = buf; s.SourceChunkBytesRemaining = 10; s.StreamPos = 0; g_OverflowSource = buf;
    e->LoadHeader(reinterpret_cast<CDataInputStream&>(s));
    if (g_OverflowCalls != 1 || At<unsigned short>(0x44) != 12 || At<float>(0x24) != 4.0f) bad |= 8;

    // out of range: nothing read, the header's zeroed sphere is copied
    s.StreamPos = 0x7ffffff0UL; g_OverflowCalls = 0;
    e->LoadHeader(reinterpret_cast<CDataInputStream&>(s));
    if (g_OverflowCalls != 0 || At<float>(0x18) != 0.0f || At<float>(0x24) != 0.0f) bad |= 16;
    if (bad) { printf("00bde290_TEST FAIL %d\n", bad); return 1; }
    printf("00bde290_TEST PASS\n");
    return 0;
}
