// NScript::CQ_EndGameFocalSitesScript::CPermanentBarrier::`scalar deleting destructor'(unsigned int) -- the implicit ~CPermanentBarrier expanded (its members, then ~CEntityScriptBase), then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCPermanentBarrier@CQ_EndGameFocalSitesScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D2D900, 48 bytes, thiscall, `ret 4`; slot 0 of the vftable 0x012CC48C, which only the constructor 0x00D2D7B0 stores.
// Calls: particle_effectVector, MyMarkerVector (~vector<CScriptThing> 0x008AC970, twice), then ~CEntityScriptBase 0x00F35B40 and operator delete 0x00BFE9BC.
// Name: the constructor 0x00D2D7B0 and slots 1 to 3 of the table are landed under their PDB names; both PDBs list the class.
// TU: VC7.1 emits it beside the vftable, in the unit of the constructor, included below with no code of its own (Option S, the landed form of 0x00C3CB00).
#include "../src/compiled/00/d2/NScriptCQEndGameFocalSitesScriptCPermanentBarrier_CPermanentBarrier_00d2d7b0.cpp"
