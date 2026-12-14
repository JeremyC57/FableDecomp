#define FABLE_TEST_LINK_SUBJECT
#include "00a043a0.cpp"
#include <stdio.h>
#include <string.h>

namespace {
static const C2DVector* argument;
static int calls;
C2DVector FABLE_FASTCALL TransformControllerInputFromRadiallyToRectangularlyLimited(const C2DVector& input)
{
    argument = &input;
    ++calls;
    return C2DVector(input.Y - 0.5f, input.X + 1.25f);
}
}
int main()
{
    for (int x=-16; x<=16; ++x) for (int y=-16; y<=16; ++y) {
        unsigned long image[sizeof(CInputEvent)/4];
        memset(image, 0x55, sizeof image);
        C2DVector input(x*0.25f,y*0.125f);
        memcpy(image,&input,sizeof input);
        unsigned long snapshot[sizeof image/4];
        memcpy(snapshot,image,sizeof image);
        const CInputEvent* event=reinterpret_cast<const CInputEvent*>(image);
        calls=0;
        C2DVector result=event->GetJoystickPosition();
        if (calls!=1 || (const void*)argument != image || memcmp(snapshot,image,sizeof image) ||
            result.X!=input.Y-0.5f || result.Y!=input.X+1.25f) return 1;
    }
    puts("1089 input images");
    puts("00a043a0_TEST PASS");
    return 0;
}
