// dynamic initializer for static CCharString CommonStaticMapHeaderEntryName @ 0x01436ECC -- constructs it from the literal, then registers its destructor with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x012246C0, oracle length 29 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push -1 ; push 0x12a20a4 ; mov ecx, 0x1436ecc ; call 0x99ebf0 ; push 0x122acf0 ; call 0x4012bc ; pop ecx ; ret 
// Compiler-generated `??__E` dynamic initializer for one static-storage object of type CCharString
// living at 0x01436ECC: it constructs it from the literal and registers the
// destructor thunk @ 0x0122ACF0 (`mov ecx,offset object ; jmp CCharString::~CCharString`, already landed)
// with _atexit @ 0x004012BC. Reconstructing the global definition below makes VC7.1 emit this
// exact function (and the thunk) from the .CRT$XCU table; the object's name is its PDB name
// (see Names below). One of 163 bodies of this shape.
#include "fable_string.h"      // CCharString: ctor @ 0x0099EBF0 / default @ 0x0099AED0, ~CCharString @ 0x0099EAE0

// Names (agentFAM09): Ego_r.pdb `dynamic initializer for 'CommonStaticMapHeaderEntryName'' (0x01019D20) + FableWin.pdb
//   (0x040076D0); both PDBs run SeaStaticMapBankFileName, WaterStaticMapBankFileName, CommonStaticMapHeaderEntryName = retail
//   0x01224680 .. 0x012246C0 (__ENGINE_SEA_STATIC_MAP_BANK_FILE__ ..); Anniv360 Test PDB (third source): S_LDATA32 CCharString
//   (internal linkage: file statics). Was g_CCharString_01436ecc.
// Linkage: the PDBs record this object as file-local (S_LDATA32, no public symbol); it is external here because the rows that use it are files of their own.
CCharString CommonStaticMapHeaderEntryName("__STATIC_MAP_COMMON_HEADER__", -1);    // 0x01436ECC
