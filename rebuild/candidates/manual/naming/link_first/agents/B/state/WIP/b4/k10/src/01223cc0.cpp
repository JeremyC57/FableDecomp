// dynamic initializer for CCharString `anonymous namespace'::CShaderStats::NoneStr @ 0x013BC440 -- constructs it from the literal, then registers its destructor with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01223CC0, oracle length 29 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push -1 ; push 0x129a14c ; mov ecx, 0x13bc440 ; call 0x99ebf0 ; push 0x122a4a0 ; call 0x4012bc ; pop ecx ; ret 
// Compiler-generated `??__E` dynamic initializer for one static-storage object of type CCharString
// living at 0x013BC440: it constructs it from the literal and registers the
// destructor thunk @ 0x0122A4A0 (`mov ecx,offset object ; jmp CCharString::~CCharString`, already landed)
// with _atexit @ 0x004012BC. Reconstructing the global definition below makes VC7.1 emit this
// exact function (and the thunk) from the .CRT$XCU table; the object's name is its PDB name
// (see Names below). One of 163 bodies of this shape.
#include "fable_string.h"      // CCharString: ctor @ 0x0099EBF0 / default @ 0x0099AED0, ~CCharString @ 0x0099EAE0

// Names (agentFAM09): Ego_r.pdb `dynamic initializer for 'CShaderStats::NoneStr'' (0x0101A730) + FableWin.pdb (0x0400ADD0);
//   both PDBs run `anonymous namespace'::CShaderStats::NoneStr, `anonymous namespace'::ShaderStats,
//   CShaderRenderManager::SingletonInstance = retail this ("(None)"), 0x01223CE0 (CShaderStats ctor 0x0098DD10), 0x01223D00.
//   Anniv360 Test PDB (third source): S_LDATA32 CCharString NoneStr (internal linkage). Was g_CCharString_013bc440.
//   Ego_r.pdb gives the static as const (?NoneStr@CShaderStats@?A0x...@@2VCCharString@@B), as the constructor 0x0098DD10 uses it.
namespace {
class CShaderStats {                                        // `anonymous namespace'::CShaderStats (ctor 0x0098DD10); only the static here
public:
    static const CCharString NoneStr;                            // 0x013BC440
};
const CCharString CShaderStats::NoneStr("(None)", -1);
}
