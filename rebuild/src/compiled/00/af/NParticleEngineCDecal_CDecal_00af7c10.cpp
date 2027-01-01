// NParticleEngine::CDecal::~CDecal() -- particle decal dtor (empty user body): ~ParentHandleList (the primitive handles), then ~PrimIDList
// Leaf: ??1CDecal@NParticleEngine@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF7C10.
// Identity: Ego_r.pdb ??1CDecal@NParticleEngine@@QAE@XZ; sizeof 0x74 (overlay FABLE_RETAIL_CDECAL).
// Callees: ~vector<CArray<long>> (out of line, as retail), ~CEnginePersistentPrimitiveBase.
// Option S thin row: inline in retail, decal.hpp 30 in FableWin.pdb and Ego_r.pdb; the unit is the row of ClearDecal 0x00AF5430; DeleteAllDecals 0x00AF5770 there has it in place.
#include "../src/compiled/00/af/NParticleEngineCParticleSystem_ClearDecal_00af5430.cpp"
