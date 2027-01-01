// NParticleEngine::SetMeshBank(const CMeshDataBank&) -- remember the mesh bank the particle mesh components draw from (stores its address)
// Leaf: ?SetMeshBank@NParticleEngine@@YIXABVCMeshDataBank@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AEAA90, 7 bytes: mov [0x013D2E0C],ecx; ret (__fastcall, no `this`).
// Naming wave 35c: Ego_r.pdb + FableWin.pdb ?SetMeshBank@NParticleEngine@@YIXABVCMeshDataBank@@@Z (the NParticleEngine accessor family 0x00AEAA00..0x00AEAB20 in
//   declaration order); the catalog carries the name. Was the stand-in `void SetCurrentThingManager(void*)`.
// Data: PMeshDataBank is an Ego_d.pdb public; Ego_r.pdb and FableWin.pdb have NParticleEngine::PMeshDataBank as a file static.
class CMeshDataBank;

namespace NParticleEngine {
extern const CMeshDataBank* PMeshDataBank;         // 0x013D2E0C (read back by GetMeshBank 0x00AEAAB0)

void __fastcall SetMeshBank(const CMeshDataBank& bank)
{
    PMeshDataBank = &bank;
}
}
