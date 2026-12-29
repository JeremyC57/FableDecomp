// std::fill(unsigned char* first, unsigned char* last, const unsigned char& val) -- STLport byte fill: copy the value, memset the range
// Retail: Fable.exe (TLC, VC7.1) @ 0x0047CE40, 46 bytes, `ret 4`.
// Callees: none (the memset intrinsic: the byte is splatted into ebx/eax, `rep stosd` for size/4 and
// `rep stosb` for the remainder).
// Shape: STLport 4.x's `unsigned char` overload of fill in a `/Gr` file, so the free function is `__fastcall` (first in
// ecx, last in edx, the value by const reference on the stack). Fable.exe calls it six times, all from byte vector code
// (0x004852C6, 0x004853AF, 0x004856BF, 0x00485BB6, 0x00485F97, 0x00485FA8), and has it expanded in place in the byte fill_n 0x0040E3A0.
// The body is the shared stlport/fable_containers.h one, a pick-any COMDAT like the copies the vector rows emit.
// Leaf: ?fill@std@@YIXPAE0ABE@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"

// Scaffolding, not retail: taking the address makes this file emit the inline function.
namespace {
typedef void (__fastcall* ByteFillFunction)(unsigned char*, unsigned char*, const unsigned char&);
ByteFillFunction AddressOfByteFill() { return &std::fill; }
}
