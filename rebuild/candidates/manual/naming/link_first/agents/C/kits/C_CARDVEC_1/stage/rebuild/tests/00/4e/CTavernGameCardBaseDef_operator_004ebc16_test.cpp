// Behaviour test for 0x004EBC16, CTavernGameCardBaseDef::operator=, linked with the row's object: the base first, then every field from +0x28 to +0x6B is copied, then the
// vectors CardOrders +0x6C and CardPack +0x78 are assigned by their own functions; nothing is written behind the object or to the source.
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

// Every call the function makes is written down as text and compared with what is wanted.
static char g_log[2048];
static void Note(const char* text, ...)
{
    size_t used = strlen(g_log); if (used > sizeof g_log - 80) return;
    va_list list; va_start(list, text); _vsnprintf(g_log + used, sizeof g_log - used - 1, text, list); va_end(list);
}

static unsigned long g_to[0x24], g_from[0x24], g_keep[0x24];           // 0x84 bytes each and three words behind
static int At(const void* p, const unsigned long* s) { int d = (int)((const char*)p - (const char*)s); return d >= 0 && d < 0x84 ? d : -1; }
static void* Told(const char* what, void* to, const void* from) { Note("%s %x from %x; ", what, At(to, g_to), At(from, g_from)); return to; }
extern "C" void* __fastcall Base(void* self, int, const void* other) { return Told("base", self, other); }
extern "C" void* __fastcall Orders(void* self, int, const void* other) { return Told("orders", self, other); }
extern "C" void* __fastcall Pack(void* self, int, const void* other) { return Told("pack", self, other); }
#pragma comment(linker, "/alternatename:??4CDefClassBase@@QAEAAV0@ABV0@@Z=@Base@12")
#pragma comment(linker, "/alternatename:??4?$vector@VCCardPositionsDef@@V?$allocator@VCCardPositionsDef@@@std@@@std@@QAEAAV01@ABV01@@Z=@Orders@12")
#pragma comment(linker, "/alternatename:??4?$vector@VCCardDef@@V?$allocator@VCCardDef@@@std@@@std@@QAEAAV01@ABV01@@Z=@Pack@12")
extern "C" void* __fastcall Assign(void* self, int, const void* other);
#pragma comment(linker, "/alternatename:@Assign@12=??4CTavernGameCardBaseDef@@QAEAAV0@ABV0@@Z")
static int Fail(const char* what) { printf("FAIL %s: %s\n", what, g_log); return 1; }

int main()
{
    int i;
    for (i = 0; i < 0x24; ++i) { g_to[i] = 0x11110000 + i; g_from[i] = 0x3f820000 + i * 0x101; }   // as floats these are ordinary numbers
    memcpy(g_keep, g_from, sizeof g_from);
    if (Assign(g_to, 0, g_from) != g_to) return Fail("result");
    if (strcmp(g_log, "base 0 from 0; orders 6c from 6c; pack 78 from 78; ") != 0) return Fail("calls");
    for (i = 0; i < 0x24; ++i) if (g_to[i] != (i >= 0x28 / 4 && i < 0x6c / 4 ? g_from[i] : 0x11110000 + i)) return Fail("a field");
    if (memcmp(g_keep, g_from, sizeof g_from) != 0) return Fail("write to the source");
    printf("004ebc16_TEST PASS\n");
    return 0;
}
