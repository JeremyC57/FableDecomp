// Behaviour test for 0x00428B10, CCountedPointer<NUISystem::CComponent>::DeleteData(void*), linked with the row's object: slot 0 of the component's class table is
// called once, on the component, with flag 1 (destroy and free); no other slot is called, and a null pointer does nothing.
#include <stdio.h>

extern "C" void __fastcall DeleteComponent(void* data);
#pragma comment(linker, "/alternatename:@DeleteComponent@4=?DeleteData@?$CCountedPointer@VCComponent@NUISystem@@@@SIXPAX@Z")

static int Deleted, Other; static void* Object; static unsigned Flag;
static void* __fastcall Destroy(void* self, int, unsigned flag) { ++Deleted; Object = self; Flag = flag; return self; }
static void* __fastcall OtherSlot(void* self, int, unsigned) { ++Other; return self; }

int main()
{
    void* table[4] = { (void*)Destroy, (void*)OtherSlot, (void*)OtherSlot, (void*)OtherSlot };
    void* object[4] = { table, 0, 0, 0 };
    DeleteComponent(0);
    if (Deleted || Other) { printf("FAIL null: %d %d\n", Deleted, Other); return 1; }
    DeleteComponent(object);
    if (Deleted != 1 || Other || Object != object || Flag != 1) { printf("FAIL deleted %d other %d flag %u\n", Deleted, Other, Flag); return 2; }
    if (object[0] != table || object[1] || object[2] || object[3]) { printf("FAIL the object changed\n"); return 3; }
    printf("PASS_00428b10\n");
    return 0;
}
