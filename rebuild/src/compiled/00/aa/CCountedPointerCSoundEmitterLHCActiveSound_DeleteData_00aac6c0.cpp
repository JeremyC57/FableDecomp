// CCountedPointer<CSoundEmitterLH::CActiveSound>::DeleteData(void* data) -- the counted pointer's per-type deleter: `delete (CActiveSound*)data`,
//   null-guarded, through the virtual deleting destructor (slot 0, flag 1)
// Leaf: ?DeleteData@?$CCountedPointer@VCActiveSound@CSoundEmitterLH@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AAC6C0, 11 bytes, __fastcall, plain `ret`: `test ecx,ecx ; je ; mov eax,[ecx] ; push 1 ; call [eax] ; ret`.
//   Its only reference is the count-block store `mov [eax+4],offset 0x00AAC6C0` in the landed constructor 0x00AAC820 of the same instantiation.
// Identity: engine/CCountedPointer.h DeleteData (`SIXPAX@Z`, static __fastcall void(void*)); the instantiation is the landed constructor's
//   (CCountedPointer<CSoundEmitterLH::CActiveSound>), and Anniversary 360 RTTI names the twin
//   ?DeleteData@?$CCountedPointer@VCActiveSound@CSoundEmitterUN@@@@SAXPAX@Z. No PC PDB set names this instantiation (descriptive line).
// Option S thin row: the constructor's TU takes DeleteData's address and emits this pick-any COMDAT byte-identical to retail
//   (the CCountedPointer<CEntityScriptBase>::DeleteData 0x00CDEE00 shape).
#include "../src/compiled/00/aa/CCountedPointerCSoundEmitterLHCActiveSound_CCountedPointer_00aac820.cpp"
