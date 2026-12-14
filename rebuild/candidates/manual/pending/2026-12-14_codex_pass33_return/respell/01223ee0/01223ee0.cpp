// Leaf: _$E1
// Flags: /O2 /Oy /W3
// Select its own CRT entry from the four original globals.
// lib_streaming_font_bank.obj. The debug PDB lists these four globals in this order.
#define FABLE_RETAIL_PASS22_STREAMING_FONT_CTOR
#define FABLE_RETAIL_STREAMING_FONT_CACHE_STORAGE_PASS31
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CARRAY
#include "rebuild_abi.h"
#include "engine/CTexture.h"
#include "engine/CArray.h"
#include "engine/StreamingFontCache.h"
namespace {
CTexture GFontTextureCache;
CArray<unsigned char> GFontPixelLookupTable;

StreamingFontCacheBufferData_static<32, 32> g_StreamingFontCacheBufferData(0, &g_StreamingFontCacheBufferData2);
StreamingFontCacheBufferData_static<64, 64> g_StreamingFontCacheBufferData2(&g_StreamingFontCacheBufferData, 0);
}
