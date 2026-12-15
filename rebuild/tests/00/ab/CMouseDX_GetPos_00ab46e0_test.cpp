#include <stdio.h>
#include "candidates/mouse_dx_accessors_compiled.h"

void CMouseDX::SetPos(const C2DVector*) {}

int main()
{
    fable_u8 storage[sizeof(CMouseDX)];       // PLAN3 S2_HDRA: no object (its vtable now names every virtual member); the storage form of the other CMouseDX tests
    CMouseDX& mouse = *reinterpret_cast<CMouseDX*>(storage);
    C2DVector output;
    mouse.PositionX = 12.25f;
    mouse.PositionY = -6.5f;
    output.X = output.Y = 0.0f;
    mouse.CMouseDX::GetPos(&output);
    if (output.X != mouse.PositionX || output.Y != mouse.PositionY)
        return 1;
    printf("MOUSE_DX_GETPOS_TEST PASS\n");
    return 0;
}
