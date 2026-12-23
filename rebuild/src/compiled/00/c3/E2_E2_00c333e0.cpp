// CODA_DebugSetMessages(int) -- empty in the release library
// Leaf: _CODA_DebugSetMessages@4
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C333E0, 3 bytes: `ret 4`. Its caller is 0x00C1C1A0, which passes 0 before it creates the library.
// Name: GameCODA 2.10 SDK CODAApi.lib, ApiGlobal.obj _CODA_DebugSetMessages@4 (3 bytes, the same place among the functions of that object); one source.
extern "C" void __stdcall CODA_DebugSetMessages(int)
{
}
