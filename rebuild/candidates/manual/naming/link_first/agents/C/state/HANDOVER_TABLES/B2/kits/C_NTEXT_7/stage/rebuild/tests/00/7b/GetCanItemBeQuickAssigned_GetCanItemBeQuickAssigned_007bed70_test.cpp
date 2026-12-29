// Behaviour test for 0x007BED70: NThingShot::CTCShotDefinitionBase::IsKnockDown() const -- the flag at +0x66
// Only that byte counts.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" bool __fastcall Function(const void* self);
#pragma comment(linker, "/alternatename:@Function@4=?IsKnockDown@CTCShotDefinitionBase@NThingShot@@QBE_NXZ")
int main()
{
    unsigned char object[0x80]; for (int other = 0; other < 2; ++other) for (int flag = 0; flag < 2; ++flag) { memset(object, other, sizeof object); object[0x66] = (unsigned char)flag; CHECK(Function(object) == (flag != 0)); }
    printf(g_fails ? "007bed70_TEST FAIL\n" : "OK_007bed70\n");
    return g_fails ? 1 : 0;
}
