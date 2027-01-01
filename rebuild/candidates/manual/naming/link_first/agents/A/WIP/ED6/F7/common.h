// ---- the row's own object: @@WHAT@@
// The test lets the row's constructor make the object and then ends it through slot 0 of the table that the constructor wrote, as `delete` does.
// What stands outside the object (the base class, the destructors, operator delete) is played by the functions below; they count their calls.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
namespace row_object {
static int g_base_made, g_base_ended, g_freed; static void* g_last_freed;
static bool Wrong(const char* what, int number) { printf("row object: %s (case %d)\n", what, number); return false; }
typedef void* (__fastcall* SlotZero)(void* self, int, unsigned int flags);
static void* EndBySlotZero(void* object, unsigned int flags) { return (**(SlotZero**)object)(object, 0, flags); }
}
void __cdecl operator delete(void* p) { if (p) { ++row_object::g_freed; row_object::g_last_freed = p; } }   // the memory stays, so that it can be looked at
