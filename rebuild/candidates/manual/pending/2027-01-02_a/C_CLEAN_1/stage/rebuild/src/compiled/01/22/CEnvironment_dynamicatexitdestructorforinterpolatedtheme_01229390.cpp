// CEnvironment::RenderUpdate'::`5'::`dynamic atexit destructor for 'interpolated_theme''() -- destroy the function-local static CBlendedEnvironmentTheme interpolated_theme at exit
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) @ 0x01229390, 10 bytes: `mov ecx, offset 0x013BA900 ; jmp 0x006B5D80`
//   (~NEnvironmentInternal::CBlendedEnvironmentTheme on the static).
// Identity (two sources): (1) the only reference to 0x01229390 is the `push offset 0x01229390 ; call atexit 0x004012BC` at 0x006B43C5
//   inside CEnvironment::RenderUpdate 0x006B42F0, right after the guarded default construction of the static at 0x013BA900
//   (guard 0x013BAAF4 bit 0; ctor ??0CBlendedEnvironmentTheme@NEnvironmentInternal@@QAE@XZ 0x008864A0); (2) both PDB name sets list
//   `CEnvironment::RenderUpdate'::`5'::`dynamic atexit destructor for 'interpolated_theme'' (donors 0x0400F700 / 0x0101C0B0).
//   Static: ?interpolated_theme@?4??RenderUpdate@CEnvironment@@QAEXM@Z@4VCBlendedEnvironmentTheme@NEnvironmentInternal@@A.
//   The catalog's "OnPostRelocation_Callback" was a guess. VC7.1 emits the stub as the TU-local `_$E2` in .text$yd (precedent 0x01229170).
// Callees: ??1CBlendedEnvironmentTheme@NEnvironmentInternal@@QAE@XZ 0x006B5D80.
// Option S thin row: VC7.1 writes the function in the object of CEnvironment::RenderUpdate 0x006B42F0, included below; no code of its own.
#include "../src/compiled/00/6b/CEnvironment_RenderUpdate_006b42f0.cpp"
