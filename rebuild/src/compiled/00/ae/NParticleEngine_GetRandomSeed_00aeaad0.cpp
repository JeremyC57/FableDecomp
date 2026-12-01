// NParticleEngine::GetRandomSeed() -- return a reference to the particle engine's random seed word NParticleEngine::RandomSeed, which callers pass as the seed of GFFloatRandom 0x004978A0 / C3DVector::GetRandomUnitVector 0x00A145C0
// Leaf: ?GetRandomSeed@NParticleEngine@@YIAAKXZ
// Naming wave 35c: FableWin.pdb + Ego_r.pdb `?GetRandomSeed@NParticleEngine@@YIAAKXZ` (sibling SetRandomSeed `?SetRandomSeed@NParticleEngine@@YIXK@Z`);
// was the propagated label AddChildPrimitive.
// The seed word (wfb1, 2026-12-01; was the typed-in address): Ego_d.pdb PUB32 ?RandomSeed@NParticleEngine@@3KA (one PDB), the only
// unsigned long of the namespace in that set; retail 0x013D2E10 is the word SetRandomSeed 0x00AEAAC0 stores (`mov [13D2E10h], ecx`) and
// this function returns by reference (`mov eax, offset RandomSeed ; ret`).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AEAAD0.
namespace NParticleEngine {
extern unsigned long RandomSeed;                         // 0x013D2E10
unsigned long& __fastcall GetRandomSeed()
{
    return RandomSeed;
}
}
