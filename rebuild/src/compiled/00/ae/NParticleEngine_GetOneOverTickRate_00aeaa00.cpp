// NParticleEngine::GetOneOverTickRate() -- the particle tick interval (1 / tick rate) the update code steps by
// Leaf: ?GetOneOverTickRate@NParticleEngine@@YIMXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AEAA00, 7 bytes: fld dword [0x01399508]; ret (__fastcall, no `this`).
// Naming wave 35c: Ego_r.pdb + FableWin.pdb ?GetOneOverTickRate@NParticleEngine@@YIMXZ (the NParticleEngine accessor family 0x00AEAA00..0x00AEAB20 in
//   declaration order); the catalog carries the name. Was the stand-in `float GetMaxDrawDistance()` (old file global_GetMaxDrawDistance_00aeaa00.cpp); the data is ?OneOverTickRate@NParticleEngine@@3MA
//   (Ego_d.pdb; first value 1 / 15), written by SetTickRate 0x00AEA9D0.

namespace NParticleEngine {
extern float OneOverTickRate;                    // 0x01399508

float __fastcall GetOneOverTickRate()
{
    return OneOverTickRate;
}
}
