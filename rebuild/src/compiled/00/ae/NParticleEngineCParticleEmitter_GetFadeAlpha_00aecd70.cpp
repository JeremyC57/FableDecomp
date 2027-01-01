// NParticleEngine::CParticleEmitter::GetFadeAlpha(float distance) const -- the emitter's distance fade: 0 before the fade-in start or beyond the maximum draw distance, a linear ramp up to the fade-in end, 1 until the fade-out start, then a linear ramp down to 0 at the maximum draw distance
// Leaf: ?GetFadeAlpha@CParticleEmitter@NParticleEngine@@QBEMM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AECD70, 142 bytes, __fastcall `ret 4`, result in st(0).
// Identity: FableWin.pdb name set `?GetFadeAlpha@CParticleEmitter@NParticleEngine@@QBEMM@Z` (const, float -> float); the only
//   caller is CParticleEmitter::IsVisible 0x00AED2F0 passing 0 for 2D emitters
//   and DistanceToCam otherwise.
// Layout: retail CParticleEmitter = Ego_r.pdb layout minus 0x0c: MaxDrawDistance +0x15c, FadeOutStart +0x160,
//   FadeInStart +0x164, FadeInEnd +0x168. Floats 1.0 0x0122DED8, 0.0 0x0122DEDC.
// Shape: the `||` of the two out-of-range tests puts the shared `return 0.0f` at the function end.
// Option S thin row (owner ruling 2026-11-24): the function is defined in the class (particle_emitter.hpp lines 122 to 139 in FableWin.pdb), and Ego_r.pdb has it in
//   particle_emitter.obj with its only caller IsVisible. The landed unit 0x00AED2F0 (IsVisible) emits it as a pick-any COMDAT whose bytes and relocations equal retail's;
//   it is included below with no code of its own, and compiled with that unit's catalog flags (none).
#include "../src/compiled/00/ae/NParticleEngineCParticleEmitter_IsVisible_00aed2f0.cpp"
