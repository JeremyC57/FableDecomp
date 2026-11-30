// Behaviour test for 0x0084CF60 NCameraModes::CBase::SetLeftStickLookAround(const C2DVector&): the row's defines and header; a raw
// CBase image (retail 0xA4 bytes); the call copies the vector's two words to +0x98 / +0x9C (LeftStickVector) and leaves +0x90 / +0x94
// (RightStickVector) and the rest of the image untouched.
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#include "engine/NCameraModes_CBase.h"

int main()
{
    union { double align; unsigned char bytes[0xa4]; } image;
    memset(image.bytes, 0x5a, sizeof(image.bytes));
    unsigned long raw[2];
    raw[0] = 0x40600000u;
    raw[1] = 0x40E80000u;
    reinterpret_cast<NCameraModes::CBase*>(image.bytes)->SetLeftStickLookAround(*reinterpret_cast<const C2DVector*>(raw));
    unsigned long left0, left1;
    memcpy(&left0, image.bytes + 0x98, 4);
    memcpy(&left1, image.bytes + 0x9c, 4);
    int untouched = 1;
    for (int i = 0; i < 0xa4; ++i)
        if ((i < 0x98 || i >= 0xa0) && image.bytes[i] != 0x5a)
            untouched = 0;
    if (left0 == 0x40600000u && left1 == 0x40E80000u && untouched)
        printf("0084cf60_TEST PASS\n");
    else
        printf("FAIL %08lx %08lx %d\n", left0, left1, untouched);
    return 0;
}
