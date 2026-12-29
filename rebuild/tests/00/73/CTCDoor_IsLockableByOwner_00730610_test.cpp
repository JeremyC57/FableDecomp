// Behaviour test for 0x00730610: CTCDoor::IsLockableByOwner() const -- true without a definition, else the opposite of its PreventLockingByOwner (+0x3A)
// The definition stands at +0x20 of the door.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" bool __fastcall Function(const void* self);
#pragma comment(linker, "/alternatename:@Function@4=?IsLockableByOwner@CTCDoor@@QBE_NXZ")
int main()
{
    long door[16]; unsigned char def[0x50]; memset(door, 0x5A, sizeof door); door[8] = 0; CHECK(Function(door)); door[8] = (long)def;
    for (int other = 0; other < 2; ++other) for (int prevent = 0; prevent < 2; ++prevent) { memset(def, other, sizeof def); def[0x3A] = (unsigned char)prevent; CHECK(Function(door) == !prevent); }
    printf(g_fails ? "00730610_TEST FAIL\n" : "OK_00730610\n");
    return g_fails ? 1 : 0;
}
