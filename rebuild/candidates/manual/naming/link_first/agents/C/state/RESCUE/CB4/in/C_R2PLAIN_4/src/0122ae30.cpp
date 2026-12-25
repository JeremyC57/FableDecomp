// The exit-time destruction of g_OpenAL: `mov ecx,offset object ; jmp ~CSalOpenAL`
// Retail: Fable.exe (TLC, VC7.1) @ 0x0122AE30.
// Name: the object: GameCODA SDK 2.10 CODAApi.lib SalOpenAL.obj ?g_OpenAL@@3VCSalOpenAL@@A.
// Registered with atexit by the static initialiser 0x01224BC0.
// Leaf: _$E2
// Thin row: the initializer row 0x01224bc0 defines the static object, its atexit destructor is this function.
#include "../src/compiled/01/22/staticinit_gAudioContext_01224bc0.cpp"
