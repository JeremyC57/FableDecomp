// Behaviour test for 0x009FD2B0: CGraphicDataBank::GetTextureType(const CGraphicHeader&, bool) const -- the texture type from the pixel format, the bump flag and the kind of transparency
// The whole table: signed, compressed and bump formats with every value of the transparency byte (+0x10).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" long __fastcall Function(const void* self, void*, const void* header, bool bump);
#pragma comment(linker, "/alternatename:@Function@16=?GetTextureType@CGraphicDataBank@@ABE?AW4ETextureType@1@ABVCGraphicHeader@1@_N@Z")
static unsigned char g_header[0x20]; static bool g_signed, g_compressed;
extern "C" bool __fastcall Compressed(const void* format) { CHECK(format == g_header + 0x0C); return g_compressed; }
extern "C" bool __fastcall Signed(const void* format) { CHECK(format == g_header + 0x0C); return g_signed; }
#pragma comment(linker, "/alternatename:?IsCompressed@CPixelFormat@@QBE_NXZ=@Compressed@4")
#pragma comment(linker, "/alternatename:?IsSigned@CPixelFormat@@QBE_NXZ=@Signed@4")
int main()
{
    static const long table[2][2][5] = { { { 6, 7, 7, 7, 7 }, { 0, 1, 2, 3, 1 } }, { { 8, 9, 9, 9, 9 }, { 4, 5, 5, 5, 5 } } };          // [bump][compressed][transparency 0 to 4]
    for (int s = 0; s < 2; ++s) for (int c = 0; c < 2; ++c) for (int b = 0; b < 2; ++b) for (int t = 0; t < 256; ++t) {
        g_signed = s != 0; g_compressed = c != 0; memset(g_header, 0xFF, sizeof g_header); g_header[0x10] = (unsigned char)t; CHECK(Function(0, 0, g_header, b != 0) == (s ? 10 : table[b][c][t > 4 ? 0 : t]));
    }
    printf(g_fails ? "009fd2b0_TEST FAIL\n" : "009fd2b0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
