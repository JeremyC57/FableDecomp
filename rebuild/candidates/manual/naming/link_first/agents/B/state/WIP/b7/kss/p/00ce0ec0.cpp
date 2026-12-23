// NScript::CPersonalScript_GlobalThingsScript::CEndGameBarrier::`scalar deleting destructor'(unsigned int) -- the implicit ~CEndGameBarrier expanded (its members, then ~CEntityScriptBase), then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCEndGameBarrier@CPersonalScript_GlobalThingsScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CE0EC0, 48 bytes, thiscall, `ret 4`; slot 0 of the vftable 0x012C3434, which only the constructor 0x00CDFEB0 stores.
// Calls: ForceField1, ForceField2 (~CScriptThing 0x004AA840, twice), then ~CEntityScriptBase 0x00F35B40 and operator delete 0x00BFE9BC.
// Name: the constructor 0x00CDFEB0 and slots 1 to 3 of the table are landed under their PDB names; both PDBs list the class.
// TU: VC7.1 emits it beside the vftable, in the unit of the constructor, included below with no code of its own (Option S, the landed form of 0x00C3CB00).
#include "../src/compiled/00/cd/NScriptCPersonalScriptGlobalThingsScriptCEndGameBarrier_CEndGameBarrier_00cdfeb0.cpp"
