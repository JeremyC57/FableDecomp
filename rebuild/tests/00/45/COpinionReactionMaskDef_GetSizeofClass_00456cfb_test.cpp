// Behaviour test for 0x00456CFB, COpinionReactionMaskDef::GetSizeofClass, linked with the row's object: 0x48, whatever the object holds.
#include <stdio.h>
#include <string.h>

extern "C" unsigned long __fastcall GetSize(void* self);
#pragma comment(linker, "/alternatename:@GetSize@4=?GetSizeofClass@COpinionReactionMaskDef@@UAEKXZ")

int main()
{
    static unsigned char object[0x50], before[0x50];
    for (int fill = 0; fill < 256; fill += 51) {
        memset(object, fill, sizeof object); memcpy(before, object, sizeof object);
        unsigned long size = GetSize(object);
        if (size != 0x48) { printf("FAIL size %lu\n", size); return 1; }
        if (memcmp(object, before, sizeof object) != 0) { printf("FAIL the object changed\n"); return 1; }
    }
    printf("COpinionReactionMaskDef_00456cfb_TEST PASS\n");
    return 0;
}
