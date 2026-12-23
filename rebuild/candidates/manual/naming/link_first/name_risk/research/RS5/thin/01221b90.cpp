// dynamic initializer for const long `anonymous namespace'::MIN_TIME_TO_LEAVE_BETWEEN_SITTINGS @ 0x013BB6FC = CMainGameComponent::GetConstantFPS() * 10
// Leaf: _$E11
// Unit: Option S thin row of 0x009397E0, whose file defines the variable and holds this function; it has no code of its own (RS5, 2026-12-23).
// Naming wave 18: the global stand-in g_01375550 (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01221B90, oracle length 16 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  mov eax, dword ptr [0x1375550] ; lea eax, [eax + eax*4] ; shl eax, 1 ; mov dword ptr [0x13bb6fc], eax ; ret 
// Compiler-generated `??__E` initializer of a static-storage long computed from another global
// (0x01375550, defined elsewhere, so not folded) scaled by 10. The object carries its PDB name (see Names below).
#include "../src/compiled/00/93/CAIStateGroupSitRoundCampfire_OnReplace_009397e0.cpp"
