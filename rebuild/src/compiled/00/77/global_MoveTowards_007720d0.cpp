// Drift(float current, float target, float step) -- step a float toward a target: snap to the target once it is closer than one step, otherwise move one step down or up toward it
// Leaf: ?Drift@@YIMMMM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007720D0, 63 bytes (+ int3 padding), `ret 0Ch`, result in st(0).
// Name: FableWin.pdb 0x0261C950 and the Ego_r.pdb name set 0x0077F0D0 `?Drift@@YIMMMM@Z` (__fastcall float(float, float, float): no
//   argument is integral, so all three stay on the stack and the callee pops them -- the same bytes as the __stdcall spelling the row had).
//   NFB5 (2026-12-08, acctB_b12b7) respelt the made-up `?MoveTowards@@YGMMMM@Z` (catalogued `Math_LerpFloat`, then `MoveTowards`) to it.
// Callers: CTCShop::UpdateStock 0x00775350 only (calls at 0x007754C4 / 0x00775508 / 0x00775546; FableWin's UpdateStock 0x0261C9D0 calls
//   Drift 5 times: retail expands it at the other 2 sites). `current = Drift(current, target, step)` on shop stock values.
// Constant: 0.0f @ 0x0122DEDC (the float literal pool).
// Shape: `diff = current - target; if (fabs(diff) < step) return target; if (diff > 0) return current - step;
//   return current + step;` -- the less-than test is `test ah,5 ; jp`, the greater-than one `test ah,41h ; jne`, and the
//   difference stays on the x87 stack across both compares.
#include "rebuild_abi.h"
#include <math.h>

float FABLE_FASTCALL Drift(float current, float target, float step)
{
    float diff = current - target;
    if (fabs(diff) < step)
        return target;
    if (diff > 0.0f)
        return current - step;
    return current + step;
}
