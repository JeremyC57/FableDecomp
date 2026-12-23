// CStaticMapBankFile::CStaticMapBankFile() -- base CBankFileAsync constructor, own vtable, then SetNonCached(true)
// Leaf: ??0CStaticMapBankFile@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B3ECC0, length 27 bytes (+ int3 padding).
// Callees: CBankFileAsync::CBankFileAsync @ 0x009D5F80 (stores vtable 0x0129B8D4 and zeroes +0x110/+0x114),
// CBankFileAsync::SetNonCached(bool) @ 0x009D5230 (empty `ret 4`; one bool argument pushed as 1).
// Vtable 0x012A1EE4 is CStaticMapBankFile (rtti-vtables.tsv); the manifest module
// CCombatAbilityUseProjectileWeaponDef is a propagated label and wrong.
// Shape: `push esi ; mov esi,ecx ; call base ; push 1 ; mov ecx,esi ; mov [esi],vtable ; call setter ; mov eax,esi`.
// Unit: both PDBs with this function have it in engine_world_map.obj (Ego_d, FableWin), the object of CEngineWorldMap's constructor 0x00B423F0, which has it expanded.
//   That row defines it as an ordinary function; it is included below with no code of its own (thin row).
#include "../src/compiled/00/b4/CEngineWorldMap_CEngineWorldMap_00b423f0.cpp"
