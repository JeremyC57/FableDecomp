// Leaf: ?SetAxes@CJoystickDX@@UAEXABVC2DVector@@@Z
// CJoystickDX::SetAxes(const C2DVector& axes) -- store the two axis values (retail +0xd18 / +0xd1c, declared as the header's retail-only longs) by a plain dword copy
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB78E0, 24 bytes, `ret 4`.
// Layout: engine/CJoystickDX.h types the two retail-only words `f` / `f_2` as long; retail copies them as dwords
//         (`mov edx,[eax] ; mov [ecx+0D18h],edx`), so the float axes are written through float views of those words
//         (a float-to-long assignment would emit an _ftol call).
// Layout: retail STLport 4.6 container sizes put the PDB member on these bytes; renamed `f` -> `XAxis`, `f_2` -> `YAxis`.
#define FABLE_RETAIL_CJOYSTICKDX_SELFROWS_HP_DEV2P1_2
#define FABLE_RETAIL_CJOYSTICK_VIRTUALS
#define FABLE_RETAIL_CJOYSTICKDX
#define FABLE_RETAIL_CJOYSTICKDX_RUMBLE_DECLS
#include "engine/CJoystickDX.h"
class C2DVector { public: float x; float y; };

void CJoystickDX::SetAxes(class C2DVector const & v)
{
    *(float*)&XAxis = v.x;
    *(float*)&YAxis = v.y;
}
