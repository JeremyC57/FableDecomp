// Behaviour test for 0x004F9145 CHeroExperienceDef::Copy: links the row object. Its assignment of the whole class is the compiler's own function and is in that
// object too; the callees of the assignment are defined here and record `this` and the argument. The test checks that CDefClassBase::operator=
// gets both objects once, that each of the 11 vectors and maps is assigned once from the same place of the source, and that every other word is copied.
// No class body is defined here: the functions are reached through extern "C" __fastcall names mapped by /alternatename (ecx = this, edx unused,
//   the argument popped by the callee: the __thiscall frame); size and offsets are those of Fable.exe.
#include <stdio.h>
#include <string.h>

static const long Size = 0xb4;          // sizeof the class
static const long First = 0x28;         // the first member behind the base
static const long Offsets[11] = { 0x28, 0x34, 0x40, 0x4c, 0x58, 0x6c, 0x78, 0x84, 0x90, 0x9c, 0xa8 };
static long g_dst[Size / 4];
static long g_src[Size / 4];
static int g_base = 0;
static int g_seen[11];
static int g_bad = 0;
extern "C" void* __fastcall base_assign(void* self, int edx_unused, const void* other) { if (self != g_dst || other != g_src) g_bad = 1; ++g_base; return self; }   // CDefClassBase::operator=
extern "C" void* __fastcall member_assign(void* self, int edx_unused, const void* other)
{
    long at = (long)((char*)self - (char*)g_dst);
    if ((const char*)other - (const char*)g_src != at) g_bad = 2;
    int i = 0;
    while (i < 11 && Offsets[i] != at) ++i;
    if (i == 11) g_bad = 3; else ++g_seen[i];
    return self;
}
#pragma comment(linker, "/alternatename:??4CDefClassBase@@QAEAAV0@ABV0@@Z=@base_assign@12")
#pragma comment(linker, "/alternatename:??4?$_Rb_tree@JU?$pair@$$CBJVCDefString@@@std@@U?$_Select1st@U?$pair@$$CBJVCDefString@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCDefString@@@std@@@2@@std@@QAEAAV01@ABV01@@Z=@member_assign@12")
#pragma comment(linker, "/alternatename:??4?$_Rb_tree@JU?$pair@$$CBJVCComboMultiplierData@@@std@@U?$_Select1st@U?$pair@$$CBJVCComboMultiplierData@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCComboMultiplierData@@@std@@@2@@std@@QAEAAV01@ABV01@@Z=@member_assign@12")
#pragma comment(linker, "/alternatename:??4?$_Rb_tree@W4EDamageAttribute@@U?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@std@@U?$_Select1st@U?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@std@@@3@U?$less@W4EDamageAttribute@@@3@V?$allocator@U?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@std@@@3@@std@@QAEAAV01@ABV01@@Z=@member_assign@12")
#pragma comment(linker, "/alternatename:??4?$vector@VCAttackHistoryCombo@@V?$allocator@VCAttackHistoryCombo@@@std@@@std@@QAEAAV01@ABV01@@Z=@member_assign@12")
#pragma comment(linker, "/alternatename:??4?$vector@JV?$allocator@J@std@@@std@@QAEAAV01@ABV01@@Z=@member_assign@12")

extern "C" void __fastcall row_copy(void* self, int edx_unused, const void* other);   // the row's CHeroExperienceDef::Copy
#pragma comment(linker, "/alternatename:@row_copy@12=?Copy@CHeroExperienceDef@@UAEXPBVCDefClassBase@@@Z")

int main(void)
{
    long i;
    for (i = 0; i < Size / 4; ++i) g_src[i] = 0x01010101 * (i % 100 + 1);
    row_copy(g_dst, 0, g_src);
    if (g_base != 1) g_bad = 4;
    for (i = 0; i < 11; ++i) if (g_seen[i] != 1) g_bad = 5;
    for (i = First / 4; i < Size / 4; ++i) {
        bool member = false;
        for (int j = 0; j < 11; ++j) if (i * 4 >= Offsets[j] && i * 4 < Offsets[j] + 12) member = true;
        if (g_dst[i] != (member ? 0 : g_src[i])) g_bad = 6;
    }
    if (g_bad) { printf("FAIL_004f9145 %d\n", g_bad); return 1; }
    printf("PASS_004f9145\n");
    return 0;
}
