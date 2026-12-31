// Behaviour test for 0x0043F450 CEnginePrimitiveHandle::CEnginePrimitiveHandle(const CEnginePrimitiveHandle&): links the row's object; the row and its callees are bound by their linker names.
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@base_dtor@8")
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=@base_ctor@8")
#pragma comment(linker, "/alternatename:@row@12=??0CEnginePrimitiveHandle@@QAE@ABV0@@Z")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) if (!(x)) { printf("FAIL case %d line %d\n", g_case, __LINE__); return 1; }
static int g_case;
#pragma comment(linker, "/alternatename:_handle_table=??_7CEnginePrimitiveHandle@@6B@")
extern "C" void* handle_table[]; static int g_base;
extern "C" void* __fastcall base_ctor(void* t, void*) { ++g_base; return t; }
extern "C" void __fastcall base_dtor(void*, void*) { ++g_base; }
extern "C" unsigned long* __fastcall row(unsigned long* t, void*, const unsigned long* other);

int main()
{
    static const unsigned long counts[] = { 1, 2, 7, 0x7fffffff };
    for (int with = 0; with < 2; ++with) for (int c = 0; c < 4; ++c) {
        ++g_case; unsigned long object[4] = { 0x11111111, counts[c], 0x22222222, 0x33333333 }, other[4] = { 0x44444444, 0, 0x55555555, 0x66666666 }, made[4] = { 0x77777777, 0x88888888, 0x99999999, 0xaaaaaaaa };
        other[1] = with ? (unsigned long)object : 0; g_base = 0;
        CHECK(row(made, 0, other) == made);
        CHECK(made[0] == (unsigned long)handle_table && made[1] == other[1] && made[2] == 0x99999999 && made[3] == 0xaaaaaaaa);
        CHECK(object[0] == 0x11111111 && object[1] == counts[c] + (with ? 1 : 0) && object[2] == 0x22222222 && object[3] == 0x33333333);
        CHECK(other[0] == 0x44444444 && other[1] == (with ? (unsigned long)object : 0) && other[2] == 0x55555555 && g_base == 0);
    }
    puts("OK_0x0043f450");
    return 0;
}
