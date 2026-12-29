// Behaviour test for 0x007BED80: NThingShot::CTCShotDefinitionBase::IsDecapitate() const -- the flag at +0x67
// Only that byte counts.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" bool __fastcall Function(const void* self);
#pragma comment(linker, "/alternatename:@Function@4=?IsDecapitate@CTCShotDefinitionBase@NThingShot@@QBE_NXZ")
int main()
{
    unsigned char object[0x80]; for (int other = 0; other < 2; ++other) for (int flag = 0; flag < 2; ++flag) { memset(object, other, sizeof object); object[0x67] = (unsigned char)flag; CHECK(Function(object) == (flag != 0)); }
    printf(g_fails ? "007bed80_TEST FAIL\n" : "OK_007bed80\n");
    return g_fails ? 1 : 0;
}
