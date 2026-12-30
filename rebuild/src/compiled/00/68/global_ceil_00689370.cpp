// floor(float value) -- the float overload of <math.h>: the double floor of the CRT, narrowed
// Leaf: ?floor@@YAMM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00689370, 19 bytes. FableWin.pdb: math.h line 520, so an inline function that the compiler wrote out.
// Callee: floor(double) of MSVCR71 through the import thunk 0x00BFEB8A. Callers: the input processes, 0x0068AC70 .. 0x006913F7.
#include <math.h>
namespace {
float Emit(float value) { return floor(value); }   // Fidelity: scaffolding, not retail; the copy is written out for it
float (*const s_emit)(float) = Emit;
}
