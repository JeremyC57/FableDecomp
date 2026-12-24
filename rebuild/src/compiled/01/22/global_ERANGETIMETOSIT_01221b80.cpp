// dynamic initializer for const long `anonymous namespace'::RANGE_TIME_TO_SIT @ 0x013BB6F8 = CMainGameComponent::GetConstantFPS() * 120
// Leaf: _$E7
// Naming wave 18: the global stand-in g_01375550 (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x009392A0, whose file defines the variable and holds this function; it has no code of its own.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01221B80, oracle length 14 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  mov eax, dword ptr [0x1375550] ; imul eax, eax, 0x78 ; mov dword ptr [0x13bb6f8], eax ; ret 
// Compiler-generated `??__E` initializer of a static-storage long computed from another global
// (0x01375550, defined elsewhere, so not folded) scaled by 120. The object carries its PDB name (see Names below).
#include "../src/compiled/00/93/CAIStateGroupSitRoundCampfire_Update_009392a0.cpp"
