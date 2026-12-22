// `dynamic atexit destructor for 'ShaderStats'' -- mov ecx,013BC444 ; jmp ~CShaderStats 0x0098DD90
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) @ 0x0122A4B0
// Option S thin row: VC7.1 emits it only in the unit that defines the object, included below; no code of its own (the static initializer / atexit pair rule).
#include "../src/compiled/00/98/CShaderStats_CShaderStats_0098dd10.cpp"
