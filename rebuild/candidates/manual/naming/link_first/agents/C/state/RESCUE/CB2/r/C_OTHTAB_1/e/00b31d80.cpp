// CEngineSceneEnumerator::CEngineSceneEnumerator() -- base CBase() then this class's vtable
// Leaf: ??0CEngineSceneEnumerator@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B31D80, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CBaseClassNonCopyable::CBaseClassNonCopyable ; mov dword ptr [esi],offset CEngineSceneEnumerator::`vftable' ; mov eax,esi ; pop esi ; ret
// Its base constructor 0x0099A2F0 runs, then the class table 0x012A12E8 is stored. Both PDBs mark the constructor as compiler-generated, so the class declares none; Fable.exe never
// calls this function, its users expand it.
// Thin row: the file of CEnginePrimitiveRenderer::ResetVisibilityRatios 0x00B320A0 builds an enumerator and with it writes this function.
#include "../src/compiled/00/b3/CEnginePrimitiveRenderer_ResetVisibilityRatios_00b320a0.cpp"
