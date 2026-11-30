// CThingFilter_OverlappingArea::operator()(CThing* thing) const -- true when the thing's bounding centre lies in the filter area grown by the thing's radius (rounded up)
// Leaf: ??RCThingFilter_OverlappingArea@@QBE_NABVCThing@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0050EF30, length 242 bytes, `ret 4`, ebp frame.
// Callees: CTCPhysicsBase::GetBoundingInfo(C3DVector*, float*) @ 0x006AF640, __ftol2 @ 0x00BFEA70 (six times).
// Shape: the radius out-value (homed in the dead `thing` argument slot) is rounded up in place by the engine's inline-asm
// ceiling helper and, being address-taken, is read back as a memory operand by the four box-edge conversions; the six `(long)`
// casts are __ftol2 calls.
// Retail-asm: 0x0050EF6A..0x0050EF84 `fld [ebp-10h] ; fadd [ebp-0Ch] ; fistp dword ptr [ebp-4] ; fild [ebp-4] ; fsub [ebp-8] ; fstp [ebp-14h] ; mov eax,[ebp-10h] ; cmp eax,[ebp-14h] ; jne ; dec dword ptr [ebp-4]` -- the engine's inline-assembly ceiling helper expanded in place (0.5f / 1.0f stored as frame constants, a bare dword fistp into a named long, the bit compare and `jne ; dec dword ptr` in the same 10-instruction block: rasm1 family (b)). VC7.1 emits no bare dword fistp from C++ (`(long)x` calls __ftol2, /QIfist gives `fistp qword`, /arch:SSE2 cvttss2si: rasm1 probe family (a)); the result is read back by C++ after the block.
// Helper (2026-11-03 asm twins): the retail inline-asm block is the shared engine/GFFloatToLongCeil.h (two-path: the byte-matching asm, and a FABLE_PORTABLE C++ twin); this row carries no asm of its own.
#pragma optimize("y", off)
#include "engine/C3DVector.h"
class C2DBoxI { public:
    long X0, Y0, X1, Y1;
    C2DBoxI() { }
    C2DBoxI(const C2DBoxI& o) : X0(o.X0), Y0(o.Y0), X1(o.X1), Y1(o.Y1) { }
    // grow the box by a float amount on every side (the four __ftol2 calls are the `(long)` casts)
    void Grow(float amount)
    {
        X1 = (long)(X1 + amount);
        X0 = (long)(X0 - amount);
        Y0 = (long)(Y0 - amount);
        Y1 = (long)(Y1 + amount);
    }
};
class CTCPhysicsBase {
public:
    void GetBoundingInfo(C3DVector& centre, float& radius) const;   // 0x006AF640 Ego_r / FableWin ?GetBoundingInfo@CTCPhysicsBase@@QBEXAAVC3DVector@@AAM@Z (NF533: was the pointer stand-in)
};
#include "engine/CThing.h"
// NF533 (2026-11-30): the row-local filter class ported onto engine/CThingFilter_OverlappingArea.h under its opt-in
//   FABLE_RETAIL_MINIMAP_AREA_FILTER_PASS31 (Ego_r / FableWin ??RCThingFilter_OverlappingArea@@QBE_NABVCThing@@@Z, the spelling the
//   landed caller 0x006437D0 binds; Area +0x00 as const C2DBoxI&).
#define FABLE_RETAIL_MINIMAP_AREA_FILTER_PASS31
#include "engine/CThingFilter_OverlappingArea.h"

// the engine's inline-assembly FPU ceiling helper (0x004FA9A0 is its standalone copy): VC7.1 expands the __forceinline body in
// place; the by-value parameter and the four locals become frame words, which is why the function carries an ebp frame.
// The whole 10-instruction block is asm (the bit compare and the memory decrement included: rasm1 family (b)); the result
// is read back by C++ after the block.
#include "engine/GFFloatToLongCeil.h"
bool CThingFilter_OverlappingArea::operator()(const CThing& thing) const
{
    if (thing.GetPhysicsTC()) {
        float radius;
        C3DVector centre;
        thing.GetPhysicsTC()->GetBoundingInfo(centre, radius);
        radius = (float)GFFloatToLongCeil(radius);          // rounded up in place: the address-taken out-value stays a memory operand
        C2DBoxI box = Area;
        box.Grow(radius);
        long x = (long)centre.X;
        long y = (long)centre.Y;
        return x >= box.X0 && x < box.X1 && y >= box.Y0 && y < box.Y1;
    }
    return false;
}