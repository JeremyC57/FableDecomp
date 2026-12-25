// NUISystem::CZoomingComponent::Pan(C2DVector movement) -- move the zoomed component by the input, kept inside its edges; a movement right after a zoom only ends the zoom
// Leaf: ?Pan@CZoomingComponent@NUISystem@@UAEXVC2DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005466B0, 314 bytes.
// Identity: slot 142 of the NUISystem::CZoomingComponent vtable 0x01247DC4, and in no other table; Ego_r.pdb / FableWin.pdb spell the function as above.
// Calls: the component's virtuals GetPosition (slot 16), GetZoom (slot 12) and ChangePosition (slot 31).
// Layout: ZoomCenter +0x160, Panning +0x178, Zooming +0x179 (Ego_r.pdb +0x190, +0x1a8, +0x1a9).
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_NORMALISE
#define FABLE_RETAIL_C2DVECTOR_ROTATE   // operator-= stands under these two
#define FABLE_RETAIL_CZOOMINGCOMPONENT_MEMBERS
#define FABLE_RETAIL_CZOOMINGCOMPONENT_OVERRIDES
#include "engine/NUISystem_CZoomingComponent.h"
namespace NUISystem {
void CZoomingComponent::Pan(C2DVector movement)
{
    if (sqrt(movement.X * movement.X + movement.Y * movement.Y) > 0.01) {
        if (!Zooming) {
            C2DVector position = GetPosition();
            C2DVector zoom = GetZoom();
            position -= movement * 30.0f;
            if (position.X > ZoomCenter.X)
                position.X = ZoomCenter.X;
            float minX = ZoomCenter.X - zoom.X * 1380.0f;
            if (position.X < minX)
                position.X = minX;
            if (position.Y > ZoomCenter.Y)
                position.Y = ZoomCenter.Y;
            float minY = ZoomCenter.Y - zoom.Y * 1892.0f;
            if (position.Y < minY)
                position.Y = minY;
            ChangePosition(position, 0.2f, false);
            Panning = true;
        } else {
            Zooming = false;
        }
    } else {
        Panning = false;
    }
}
}
