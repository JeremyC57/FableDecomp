// Behaviour test for 0x0047812D CHeroStatsDef::Copy: links the row object. Its assignment of the whole class is the compiler's own function and is in that
// object too; the callees of the assignment are defined here and record `this` and the argument. The test checks that CParentDefClassBase::operator=
// gets both objects once, that each of the 10 vectors and maps is assigned once from the same place of the source, and that every other word is copied.
// No class body is defined here: the functions are reached through extern "C" __fastcall names mapped by /alternatename (ecx = this, edx unused,
//   the argument popped by the callee: the __thiscall frame); size and offsets are those of Fable.exe.
#include <stdio.h>
#include <string.h>

static const long Size = 0x138;          // sizeof the class
static const long First = 0x3c;         // the first member behind the base
static const long Offsets[10] = { 0x70, 0xac, 0xb8, 0xc4, 0xf0, 0xfc, 0x108, 0x114, 0x120, 0x12c };
static long g_dst[Size / 4];
static long g_src[Size / 4];
static int g_base = 0;
static int g_seen[10];
static int g_bad = 0;
extern "C" void* __fastcall base_assign(void* self, int edx_unused, const void* other) { if (self != g_dst || other != g_src) g_bad = 1; ++g_base; return self; }   // CParentDefClassBase::operator=
extern "C" void* __fastcall member_assign(void* self, int edx_unused, const void* other)
{
    long at = (long)((char*)self - (char*)g_dst);
    if ((const char*)other - (const char*)g_src != at) g_bad = 2;
    int i = 0;
    while (i < 10 && Offsets[i] != at) ++i;
    if (i == 10) g_bad = 3; else ++g_seen[i];
    return self;
}
#pragma comment(linker, "/alternatename:??4CParentDefClassBase@@QAEAAV0@ABV0@@Z=@base_assign@12")
#pragma comment(linker, "/alternatename:??4?$vector@VCAbilityTrackDef@@V?$allocator@VCAbilityTrackDef@@@std@@@std@@QAEAAV01@ABV01@@Z=@member_assign@12")
#pragma comment(linker, "/alternatename:??4?$vector@MV?$allocator@M@std@@@std@@QAEAAV01@ABV01@@Z=@member_assign@12")
#pragma comment(linker, "/alternatename:??4?$vector@JV?$allocator@J@std@@@std@@QAEAAV01@ABV01@@Z=@member_assign@12")
#pragma comment(linker, "/alternatename:??4?$vector@VCAppearanceModifierScalingDef@@V?$allocator@VCAppearanceModifierScalingDef@@@std@@@std@@QAEAAV01@ABV01@@Z=@member_assign@12")

extern "C" void __fastcall row_copy(void* self, int edx_unused, const void* other);   // the row's CHeroStatsDef::Copy
#pragma comment(linker, "/alternatename:@row_copy@12=?Copy@CHeroStatsDef@@UAEXPBVCDefClassBase@@@Z")

int main(void)
{
    long i;
    for (i = 0; i < Size / 4; ++i) g_src[i] = 0x01010101 * (i % 100 + 1);
    row_copy(g_dst, 0, g_src);
    if (g_base != 1) g_bad = 4;
    for (i = 0; i < 10; ++i) if (g_seen[i] != 1) g_bad = 5;
    for (i = First / 4; i < Size / 4; ++i) {
        bool member = false;
        for (int j = 0; j < 10; ++j) if (i * 4 >= Offsets[j] && i * 4 < Offsets[j] + 12) member = true;
        if (g_dst[i] != (member ? 0 : g_src[i])) g_bad = 6;
    }
    if (g_bad) { printf("FAIL_0047812d %d\n", g_bad); return 1; }
    printf("PASS_0047812d\n");
    return 0;
}
