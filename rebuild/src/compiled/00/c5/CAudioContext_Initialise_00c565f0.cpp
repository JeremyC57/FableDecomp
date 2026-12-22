// CSalOpenAL::LoadDLL(bool force) -- load OpenAL once (again only when forced): OpenAL32.dll or wrap_oal.dll of the current directory on the DirectSound3D device, else the system OpenAL32.dll on the preferred device; the library must be Creative's
// Leaf: ?LoadDLL@CSalOpenAL@@QAE_N_N@Z
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C565F0.
// Name: GameCODA SDK 2.10 CODAApi.lib SalOpenAL.obj ?LoadDLL@CSalOpenAL@@QAEX_N@Z, whose callees are the same; retail's returns bool (al is set on every exit) and also tries the current directory.
// Naming (GEN5, 2026-12-22, kit GEN_SDK_5): the self was ?Initialise@CAudioContext@@QAE_N_N@Z.
// Unit (GEN5, 2026-12-22, kit GEN_SDK_5): 0x00C56A40 needs the body inline, so its object emits this function too, pick-any; the row is that unit.
#include "../src/compiled/00/c5/CAudioContext_Open_00c56a40.cpp"
