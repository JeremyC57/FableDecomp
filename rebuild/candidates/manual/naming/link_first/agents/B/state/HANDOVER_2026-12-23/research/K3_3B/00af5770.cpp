// NParticleEngine::CParticleSystem::DeleteAllDecals() -- delete every decal of the system: clear its primitives, destroy and pool-free the decal, unlink and free the list node, count it down; then empty the list and zero the decal count
// Leaf: ?DeleteAllDecals@CParticleSystem@NParticleEngine@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF5770, 253 bytes, `ret`. Called from CParticleSystem::Update (0x00AF59A0) right after
//   DeleteAllParticles 0x00AF56E0: the PDB pair is ?DeleteAllParticles / ?DeleteAllDecals@CParticleSystem@NParticleEngine@@QAEXXZ
//   (catalogued "CParticleSystem::DestroyDecals").
// Callees: CParticleSystem::ClearDecal(list<CDecal*>::iterator&) 0x00AF5430 (PDB), CDecal::operator delete 0x00AF8AD0 (PDB
//   ??3CDecal@NParticleEngine@@SIXPAX@Z, a static `__fastcall` pool free), free 0x00BFEA14 (STLport node / vector storage).
// Layout: CDecal (Ego_r.pdb 0x7C, vtable 0x0129F4FC): PrimIDList CArray<CArray<long>> +0x5C, ParentHandleList
//   CArray<CEnginePrimitiveHandle> +0x68 (12-byte STLport vectors; 8-byte polymorphic handles destroyed through their
//   virtual destructor); non-virtual ~CDecal inline. CParticleSystem: Decals list +0x20 (4-byte node pointer),
//   NoActiveDecals +0x4C.
// Shape: a stand-in ClearDecal body sits above the function under `auto_inline(off)` (see there); the PDB's
//   DeleteDecal(iterator&) is inline (ClearDecal, `delete *it`, erase, --NoActiveDecals, return the next
//   node); STLport `_Destroy(first, last)` takes its bounds by value (the end is loaded first); the list clear walks with `victim = n; n = n->next; free(victim)` re-reading the head after every free.
// Option S thin row of the unit 0x00AF5430: that unit holds this body, this row has no code of its own.
#include "../src/compiled/00/af/NParticleEngineCParticleSystem_ClearDecal_00af5430.cpp"
