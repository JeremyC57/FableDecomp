// NParticleEngine::CParticleEmitterManager::Create2DEmitter(long handle, const C2DVector& position, EEngine2DLayer layer, bool start,
// const CRightHandedSet& orientation) -- fetch the emitter template; if it is a 2D emitter, clone it into the active list (a
// counted-pointer local), put it at the screen position on the layer and orient it; null otherwise.
// Leaf: ?Create2DEmitter@CParticleEmitterManager@NParticleEngine@@QAEPAVCParticleEmitter@2@JABVC2DVector@@W4EEngine2DLayer@@_NABVCRightHandedSet@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AEB790, 171 bytes, `ret 14h`.
// Identity: Ego_r.pdb / FableWin.pdb, the spelling above.
// Callees: CParticleEmitterDatabase::GetEmitterTemplate 0x00AE89E0 on NParticleEngine::PEmitterDatabase 0x013D2E14,
//   CParticleEmitter::DatabaseClone 0x00AF0650 / Set2DPosition 0x00AED090 / SetOrientation 0x00AEDE60,
//   CCountedPointer<CParticleEmitter>(CParticleEmitter*) 0x00AE9450 (called COMDAT), CParticleEmitterList::Insert 0x00AEB060,
//   C3DOrientationInterpolator ctor 0x005508D0, ~CBaseClass 0x0099A2E0, operator delete 0x00BFE9BC (the inline counted release).
// Layout: the manager starts with its CParticleEmitterList (Insert takes `this`); CParticleEmitter Emitter2D = bit 11 of +0x40.
// TU: this function is one of the functions of the row 0x00AEB060 unit, included below with no code of its own (Option S thin row).
#include "../src/compiled/00/ae/NParticleEngineCParticleEmitterList_Insert_00aeb060.cpp"
